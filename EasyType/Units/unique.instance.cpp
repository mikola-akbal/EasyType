namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include <string.h>




#include ".\errors.h"
#include ".\executable.h"
#include ".\strings.h"
#include ".\Sha256.h"
#include ".\unique.instance.h"
#include ".\exception.h"




// Использование в качестве маркера временного ФАЙЛА (FILE_FLAG_DELETE_ON_CLOSE) - не подходит.
// Если процесс завершается с помощью диспетчера задач - Windows такой временный файл удаляет,
// но если случается BSOD - файл остаётся на диске, и приложение не может запуститься -
// приходится вручную удалять эти файлы-маркеры




static Framework::HANDLE Описатель_Мьютекса = null;




/// <summary>
/// Возвращает код ASCII Значения шестнадцатеричной цифры.
/// Значение должно быть в пределах 0 ... 15.
/// </summary>
char Значение_Шестнадцатеричной_Цифры_В_Код_ASCII(byte Значение)
{
	char Шестнадцатеричная_Цифра;

	if (Значение >= 0 && Значение <= 9)
	{
		Шестнадцатеричная_Цифра = 48 /* ASCII - 0 */ + Значение;
	}
	else if (Значение >= 10 && Значение <= 15)
	{
		Шестнадцатеричная_Цифра = 65 /* ASCII - A */ + Значение - 10;
	}
	else
	{
		throw new exception(L"Значение > 15");
	}

	return Шестнадцатеричная_Цифра;
}




/// <param name="Префикс_Мьютекса">Global или Local</param>
static
bool
Мьютекс_Занять(const wchar_t * Префикс_Мьютекса)
{
	executable * Исполнимый_Файл = executable_get();

	if (Исполнимый_Файл == null)
	{
		throw new exception(L"Исполнимый_Файл == null");
	}




	// Копируем путь исполнимого файла в буфер - чтобы не оперировать в общем буфере

	const uint Длина_Буфера = 4096;

	wchar_t Буфер[Длина_Буфера];




	Буфер[0] = 0x0000;

	if (!wchar_t_append(Буфер, Длина_Буфера, Исполнимый_Файл->path)) throw new exception(L"!wchar_t_append(Буфер, Длина_Буфера, executable->path)");

	uint32 Длина_Пути_В_Знаках_wchar_t = (uint32)Framework::wcslen(Буфер);




	// Вычисляем хэш SHA256 пути

	const uint Длина_Буфера_Хэша = 32;

	byte Буфер_Хэша[Длина_Буфера_Хэша];

	Sha256::Вычислить_Хэш((byte *)Буфер, Длина_Пути_В_Знаках_wchar_t * sizeof(wchar_t), Буфер_Хэша);




	// Формируем в Буфере имя мьютекса

	Буфер[0] = 0x0000;

	if (!wchar_t_append(Буфер, Длина_Буфера, Префикс_Мьютекса)) throw new exception(L"!wchar_t_append(Буфер, Длина_Буфера, Префикс_Мьютекса)");
	if (!wchar_t_append(Буфер, Длина_Буфера, L".")) throw new exception(L"!wchar_t_append(Буфер, Длина_Буфера, L\".\")");

	for (int Индекс = 0; Индекс < 32; Индекс++)
	{
		byte Байт = Буфер_Хэша[Индекс];

		byte Старшие_4_Бита = (Байт >> 4) & 0x0F;

		byte Младшие_4_Бита =  Байт       & 0x0F;




		char Старшая_Шестнадцатеричная_Цифра = Значение_Шестнадцатеричной_Цифры_В_Код_ASCII(Старшие_4_Бита);

		char Младшая_Шестнадцатеричная_Цифра = Значение_Шестнадцатеричной_Цифры_В_Код_ASCII(Младшие_4_Бита);




		const uint Длина_Шестнадцатеричного_Буфера = 3;

		wchar_t Шестнадцатеричный_Буфер[Длина_Шестнадцатеричного_Буфера];

		Шестнадцатеричный_Буфер[0] = Старшая_Шестнадцатеричная_Цифра;

		Шестнадцатеричный_Буфер[1] = Младшая_Шестнадцатеричная_Цифра;

		Шестнадцатеричный_Буфер[2] = 0x0000;




		if (!wchar_t_append(Буфер, Длина_Буфера, Шестнадцатеричный_Буфер)) throw new exception(L"!wchar_t_append(Буфер, Длина_Буфера, Шестнадцатеричный_Буфер)");
	}




	Описатель_Мьютекса = Framework::CreateMutexExW(
		null,            // [in, optional] LPSECURITY_ATTRIBUTES lpMutexAttributes,
		Буфер,           // [in, optional] LPCWSTR lpName,
		0,               // [in] DWORD dwFlags,
		MUTEX_ALL_ACCESS // [in] DWORD dwDesiredAccess
	);




	if(Описатель_Мьютекса == null)
	{
		error_last();

		error(L"CreateMutexExW() - вызов не удался. Ошибка - выше.");

		throw new exception(L"Описатель_Мьютекса == null");
	}




	Framework::DWORD Результат = Framework::WaitForSingleObject(
		Описатель_Мьютекса, // [in] HANDLE hHandle,
		0                   // [in] DWORD  dwMilliseconds - без ожидания
	);

	if (Результат == 0x00000000L) // WAIT_OBJECT_0 == 0x00000000L
	{
		return true;
	}
	// Мьютекс оказался занят
	else if (Результат == WAIT_TIMEOUT)
	{
		Framework::CloseHandle(Описатель_Мьютекса);

		return false;
	}
	else
	{
		error_last();

		error(L"Ошибка в WaitForSingleObject(). Последняя ошибка - выше.");

		throw new exception(L"Ошибка в WaitForSingleObject()");
	}
}




bool unique_instance_acquire()
{
	return Мьютекс_Занять(L"Global");
}




bool unique_instance_in_logon_session_acquire()
{
	return Мьютекс_Занять(L"Local");
}
