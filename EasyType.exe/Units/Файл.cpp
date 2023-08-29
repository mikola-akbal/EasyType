namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include "Generic.h"
#include "Память.h"
#include "Строка.h"
#include "Файл.h"




generic *
readonly
Файл::Недействительный_Описатель =
((generic *)(sint)(-1));




generic *
Файл::operator new(readonly uint Длина_В_Байтах)
{
	return Память::Выделить(Длина_В_Байтах);
}




proc
Файл::operator delete(generic * readonly Указатель)
{
	if (Указатель != null)
	{
		Память::Освободить(Указатель);
	}
}




/*	Windows: "_stat" functions in STATIC CRT have problems on Windows XP. Visual Studio Team sais: "This is not a bug".
	But they sets errno to EINVAL when file exists and arguments are correct. So, in fact, they don't work.
	Don't use it more. Use Windows functions instead.
*/




/*	Функция GetFileAttributesExW() имеет похожие проблемы.
	В частности, когда файл не существует, иногда возвращает ERROR_ALREADY_EXISTS.
	Видимо, неустраняемый баг Windows.
	От использования этой функции отказываемся.
*/




Файл::Файл()
{
	// Пустой конструктор
	// 
	// Не делает ничего, предназначен для внутреннего использования
}




Файл::Файл(readonly Файл &)
{
	Исключение_Файла Исключение_Файла;

	Исключение_Файла.Сообщение = L"Недействительный конструктор";

	Исключение_Файла.Файл = __FILEW__;

	Исключение_Файла.Номер_Строки = __LINE__;

	throw Исключение_Файла;
}




Файл *
Файл::Открыть
(
	readonly uni_16_le * readonly Путь,
	readonly uint32 Доступ,
	readonly uint32 Совместный_Доступ,
	readonly uint32 Способ_Открытия,
	readonly uint32 Флаги_И_Атрибуты
)
{
	if (Путь == null)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Путь == null";

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}




	::Файл *
	Файл =
	null;




	#define Освободить_Файл()		\
		if (Файл != null)			\
		{							\
			delete Файл;			\
		}							\




	try
	{
		Файл =
		new ::Файл();




		Файл->Описатель =
		Framework::CreateFileW
		(
			Путь,						// [in]           LPCWSTR               lpFileName
			Доступ,						// [in]           DWORD                 dwDesiredAccess
			Совместный_Доступ,			// [in]           DWORD                 dwShareMode
			null,						// [in, optional] LPSECURITY_ATTRIBUTES lpSecurityAttributes
			Способ_Открытия,			// [in]           DWORD                 dwCreationDisposition
			Флаги_И_Атрибуты,			// [in]           DWORD                 dwFlagsAndAttributes
			null						// [in, optional] HANDLE                hTemplateFile
		);




		// If the function succeeds,
		// the return value is an open handle to the specified file, device, named pipe, or mail slot.
		// 
		// If the function fails, the return value is INVALID_HANDLE_VALUE.

		if (Файл->Описатель == Недействительный_Описатель)
		{
			readonly
			Framework::DWORD
			Последняя_Ошибка =
			Framework::GetLastError();




			if (Последняя_Ошибка == ERROR_FILE_NOT_FOUND ||
				Последняя_Ошибка == ERROR_PATH_NOT_FOUND)
			{
				Файл_Не_Существует Файл_Не_Существует;

				Файл_Не_Существует.Параметры_Uni_16_Le[0] = Путь;

				Файл_Не_Существует.Параметры_Uint64[0] = Доступ;

				Файл_Не_Существует.Параметры_Uint64[1] = Совместный_Доступ;

				Файл_Не_Существует.Параметры_Uint64[2] = Способ_Открытия;

				Файл_Не_Существует.Параметры_Uint64[3] = Флаги_И_Атрибуты;

				Файл_Не_Существует.Файл = __FILEW__;

				Файл_Не_Существует.Номер_Строки = __LINE__;

				throw Файл_Не_Существует;
			}




			Исключение_Файла Исключение_Файла;

			Исключение_Файла.Сообщение = L"Ошибка в CreateFileW()";

			Исключение_Файла.GetLastError = Последняя_Ошибка;

			Исключение_Файла.Параметры_Uni_16_Le[0] = Путь;

			Исключение_Файла.Параметры_Uint64[0] = Доступ;

			Исключение_Файла.Параметры_Uint64[1] = Совместный_Доступ;

			Исключение_Файла.Параметры_Uint64[2] = Способ_Открытия;

			Исключение_Файла.Параметры_Uint64[3] = Флаги_И_Атрибуты;

			Исключение_Файла.Файл = __FILEW__;

			Исключение_Файла.Номер_Строки = __LINE__;

			throw Исключение_Файла;
		}




		return Файл;
	}
	catch (...)
	{
		Освободить_Файл();

		throw;
	}
}




Файл *
Файл::Открыть
(
	readonly uni_16_le * readonly Путь,
	readonly uint32 Доступ,
	readonly uint32 Совместный_Доступ,
	readonly uint32 Способ_Открытия
)
{
	return
	Файл::Открыть
	(
		Путь,						// readonly uni_16_le * readonly Путь
		Доступ,						// readonly uint32 Доступ
		Совместный_Доступ,			// readonly uint32 Совместный_Доступ
		Способ_Открытия,			// readonly uint32 Способ_Открытия
		Атрибуты::Нормальный		// readonly uint32 Флаги_И_Атрибуты
	);
}




proc
Файл::Закрыть(::Файл * readonly Файл)
{
	if (Файл == null)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Файл == null";

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}




	// Если описатель действительный

	if (Файл->Описатель != Недействительный_Описатель)
	{
		readonly
		Framework::BOOL
		Результат =
		Framework::CloseHandle(Файл->Описатель);




		if (!Результат)
		{
			Исключение_Файла Исключение_Файла;

			Исключение_Файла.Сообщение = L"Ошибка в CloseHandle()";

			Исключение_Файла.GetLastError = Framework::GetLastError();

			Исключение_Файла.Параметры_Указатели[0] = Файл->Описатель;

			Исключение_Файла.Файл = __FILEW__;

			Исключение_Файла.Номер_Строки = __LINE__;

			throw Исключение_Файла;
		}
	}




	delete Файл;
}




uint64
Файл::Получить_Длину()
{
	if (Описатель == Недействительный_Описатель)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Описатель == Недействительный_Описатель";

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}




	Framework::LARGE_INTEGER
	Длина_LARGE_INTEGER;




	readonly
	Framework::BOOL
	Результат =
	Framework::GetFileSizeEx
	(
		Описатель,
		&Длина_LARGE_INTEGER
	);




	if (!Результат)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Ошибка в GetFileSizeEx()";

		Исключение_Файла.GetLastError = Framework::GetLastError();

		Исключение_Файла.Параметры_Указатели[0] = Описатель;

		Исключение_Файла.Параметры_Указатели[1] = &Длина_LARGE_INTEGER;

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}




	readonly
	uint64
	Длина =
	(uint64)Длина_LARGE_INTEGER.QuadPart;




	return Длина;
}




uint64
Файл::Получить_Длину(readonly uni_16_le * readonly Путь)
{
	if (Путь == null)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Путь == null";

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}




	::Файл * Файл = null;




	#define Закрыть_Файл()				\
		if (Файл != null)				\
		{								\
			::Файл::Закрыть(Файл);		\
		}								\




	try
	{
		Файл =
		Файл::Открыть
		(
			Путь,														// readonly uni_16_le * readonly Путь
			Доступ::Чтение_Атрибутов,									// readonly uint32 Доступ

			Совместный_Доступ::Чтение |									// readonly uint32 Совместный_Доступ
			Совместный_Доступ::Запись |
			Совместный_Доступ::Удаление,

			Способ_Открытия::Открыть_Файл_Только_Если_Он_Существует		// readonly uint32 Способ_Открытия
		);




		readonly
		uint64
		Длина =
		Файл->Получить_Длину();




		Закрыть_Файл();




		return Длина;
	}
	catch (...)
	{
		Закрыть_Файл();

		throw;
	}
}




proc
Файл::Установить_Позицию
(
	readonly uint32 Отсчёт_Смещения,
	readonly int64 Смещение
)
{
	if (Описатель == Недействительный_Описатель)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Описатель == Недействительный_Описатель";

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}




	Framework::LARGE_INTEGER
	Смещение_LARGE_INTEGER;

	Смещение_LARGE_INTEGER.QuadPart = Смещение;




	readonly
	Framework::BOOL
	Результат =
	Framework::SetFilePointerEx
	(
		Описатель,					// [in]            HANDLE         hFile
		Смещение_LARGE_INTEGER,		// [in]            LARGE_INTEGER  liDistanceToMove
		null,						// [out, optional] PLARGE_INTEGER lpNewFilePointer
		Отсчёт_Смещения				// [in]            DWORD          dwMoveMethod
	);




	if (!Результат)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Ошибка в SetFilePointerEx()";

		Исключение_Файла.GetLastError = Framework::GetLastError();

		Исключение_Файла.Параметры_Указатели[0] = Описатель;

		Исключение_Файла.Параметры_Uint64[0] = Отсчёт_Смещения;

		Исключение_Файла.Параметры_Uint64[1] = (uint64)Смещение;

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}
}




proc
Файл::Установить_Длину(readonly uint64 Длина)
{
	if (Описатель == Недействительный_Описатель)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Описатель == Недействительный_Описатель";

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}




	Установить_Позицию
	(
		Файл::Отсчёт_Смещения::От_Начала,		// readonly uint32 Отсчёт_Смещения
		Длина									// readonly int64 Смещение
	);




	readonly
	Framework::BOOL
	Результат =
	Framework::SetEndOfFile(Описатель);




	if (!Результат)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Ошибка в SetEndOfFile()";

		Исключение_Файла.GetLastError = Framework::GetLastError();

		Исключение_Файла.Параметры_Указатели[0] = Описатель;

		Исключение_Файла.Параметры_Uint64[0] = Длина;

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}
}




uint32
Файл::Прочитать_Длина_Uint32
(
	byte * readonly Буфер,
	readonly uint32 Длина
)
{
	if (Описатель == Недействительный_Описатель)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Описатель == Недействительный_Описатель";

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}

	if (Буфер == null)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Буфер == null";

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}




	// Если длина чтения равна 0,
	// считаем, что чтение выполнено

	if (Длина == 0)
	{
		return 0;
	}




	Framework::DWORD
	Количество_Прочитанных_Байт;




	readonly
	Framework::BOOL
	Результат =
	Framework::ReadFile
	(
		Описатель,							// [in]                HANDLE       hFile
		Буфер,								// [out]               LPVOID       lpBuffer
		Длина,								// [in]                DWORD        nNumberOfBytesToRead
		&Количество_Прочитанных_Байт,		// [out, optional]     LPDWORD      lpNumberOfBytesRead
		null								// [in, out, optional] LPOVERLAPPED lpOverlapped
	);




	if (!Результат)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Ошибка в ReadFile()";

		Исключение_Файла.GetLastError = Framework::GetLastError();

		Исключение_Файла.Параметры_Указатели[0] = Описатель;

		Исключение_Файла.Параметры_Указатели[1] = Буфер;

		Исключение_Файла.Параметры_Указатели[2] = &Количество_Прочитанных_Байт;

		Исключение_Файла.Параметры_Uint64[0] = Длина;

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}




	return Количество_Прочитанных_Байт;
}




uint
Файл::Прочитать
(
	byte * readonly Буфер,
	readonly uint Длина
)
{
	if (Описатель == Недействительный_Описатель)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Описатель == Недействительный_Описатель";

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}

	if (Буфер == null)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Буфер == null";

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}




	// Если длина чтения равна 0,
	// считаем, что чтение выполнено

	if (Длина == 0)
	{
		return 0;
	}




	uint
	Смещение = 0;




	while (true)
	{
		readonly
		uint
		Остаток =
		Длина - Смещение;




		uint32
		Длина_Сегмента;

		if (Остаток <= Максимальное_Значение_Uint32)
		{
			Длина_Сегмента = (uint32)Остаток;
		}
		else
		{
			Длина_Сегмента = Максимальное_Значение_Uint32;
		}




		readonly
		uint32
		Прочитано_Байт =
		Прочитать_Длина_Uint32
		(
			Буфер + Смещение,		// byte * readonly Буфер
			Длина_Сегмента			// readonly uint32 Длина
		);




		Смещение += Длина_Сегмента;




		// Если прочитано меньше, чем запрошено, - закончился файл

		if (Прочитано_Байт < Длина_Сегмента)
		{
			break;
		}




		// Так быть не должно, но, на всякий случай, проверяем

		if (Прочитано_Байт > Длина_Сегмента)
		{
			Исключение_Файла Исключение_Файла;

			Исключение_Файла.Сообщение = L"Прочитано_Байт > Длина_Сегмента";

			Исключение_Файла.GetLastError = Framework::GetLastError();

			Исключение_Файла.Параметры_Указатели[0] = Описатель;

			Исключение_Файла.Параметры_Указатели[1] = Буфер;

			Исключение_Файла.Параметры_Uint[0] = Длина;

			Исключение_Файла.Параметры_Uint[1] = Смещение;

			Исключение_Файла.Параметры_Uint64[0] = Прочитано_Байт;

			Исключение_Файла.Параметры_Uint64[1] = Длина_Сегмента;

			Исключение_Файла.Файл = __FILEW__;

			Исключение_Файла.Номер_Строки = __LINE__;

			throw Исключение_Файла;
		}




		// Прочитано_Байт == Длина_Сегмента




		// После окончания чтения всех сегментов
		// смещение будет указывать точно на границу буфера

		if (Смещение == Длина)
		{
			break;
		}




		// Так быть не должно - но, на всякий случай, проверяем

		if (Смещение > Длина)
		{
			Исключение_Файла Исключение_Файла;

			Исключение_Файла.Сообщение = L"Смещение > Длина";

			Исключение_Файла.Параметры_Uint[0] = Смещение;

			Исключение_Файла.Параметры_Uint[1] = Длина;

			Исключение_Файла.Файл = __FILEW__;

			Исключение_Файла.Номер_Строки = __LINE__;

			throw Исключение_Файла;
		}




		// Смещение < Длина
		// 
		// Нужно читать следующий сегмент
	}




	return Смещение;
}




proc
Файл::Записать_Длина_Uint32
(
	readonly byte * readonly Буфер,
	readonly uint32 Длина
)
{
	if (Описатель == Недействительный_Описатель)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Описатель == Недействительный_Описатель";

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}

	if (Буфер == null)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Буфер == null";

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}




	// Если длина записи равна 0,
	// считаем, что запись выполнена

	if (Длина == 0)
	{
		return;
	}




	Framework::DWORD
	Количество_Записанных_Байт;




	readonly
	Framework::BOOL
	Результат =
	Framework::WriteFile
	(
		Описатель,							// [in]                HANDLE       hFile
		Буфер,								// [in]                LPCVOID      lpBuffer
		Длина,								// [in]                DWORD        nNumberOfBytesToWrite
		&Количество_Записанных_Байт,		// [out, optional]     LPDWORD      lpNumberOfBytesWritten
		null								// [in, out, optional] LPOVERLAPPED lpOverlapped
	);




	if (!Результат)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Ошибка в WriteFile()";

		Исключение_Файла.GetLastError = Framework::GetLastError();

		Исключение_Файла.Параметры_Указатели[0] = Описатель;

		Исключение_Файла.Параметры_Указатели[1] = Буфер;

		Исключение_Файла.Параметры_Указатели[2] = &Количество_Записанных_Байт;

		Исключение_Файла.Параметры_Uint64[0] = Длина;

		Исключение_Файла.Параметры_Uint64[1] = Количество_Записанных_Байт;

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}




	if (Количество_Записанных_Байт != Длина)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Количество_Записанных_Байт != Длина";

		Исключение_Файла.GetLastError = Framework::GetLastError();

		Исключение_Файла.Параметры_Указатели[0] = Описатель;

		Исключение_Файла.Параметры_Указатели[1] = Буфер;

		Исключение_Файла.Параметры_Указатели[2] = &Количество_Записанных_Байт;

		Исключение_Файла.Параметры_Uint64[0] = Длина;

		Исключение_Файла.Параметры_Uint64[1] = Количество_Записанных_Байт;

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}
}




proc
Файл::Записать
(
	readonly byte * readonly Буфер,
	readonly uint Длина
)
{
	if (Описатель == Недействительный_Описатель)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Описатель == Недействительный_Описатель";

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}

	if (Буфер == null)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Буфер == null";

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}




	// Если длина записи равна 0,
	// считаем, что запись выполнена

	if (Длина == 0)
	{
		return;
	}




	uint
	Смещение = 0;




	while (true)
	{
		readonly
		uint
		Остаток =
		Длина - Смещение;




		uint32
		Длина_Сегмента;

		if (Остаток <= Максимальное_Значение_Uint32)
		{
			Длина_Сегмента = (uint32)Остаток;
		}
		else
		{
			Длина_Сегмента = Максимальное_Значение_Uint32;
		}




		Записать_Длина_Uint32
		(
			Буфер + Смещение,		// readonly byte * readonly Буфер
			Длина_Сегмента			// readonly uint32 Длина
		);




		Смещение += Длина_Сегмента;




		// После окончания записи всех сегментов
		// смещение должно указывать точно на границу буфера

		if (Смещение == Длина)
		{
			break;
		}




		// Так быть не должно - но, на всякий случай, проверяем

		if (Смещение > Длина)
		{
			Исключение_Файла Исключение_Файла;

			Исключение_Файла.Сообщение = L"Смещение > Длина";

			Исключение_Файла.Параметры_Uint[0] = Смещение;

			Исключение_Файла.Параметры_Uint[1] = Длина;

			Исключение_Файла.Файл = __FILEW__;

			Исключение_Файла.Номер_Строки = __LINE__;

			throw Исключение_Файла;
		}
	}
}




bool
Файл::Существует_Ли_Файл(readonly uni_16_le * readonly Путь)
{
	if (Путь == null)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Путь == null";

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}




	::Файл *
	Файл =
	null;




	#define Закрыть_Файл()				\
		if (Файл != null)				\
		{								\
			::Файл::Закрыть(Файл);		\
		}								\




	try
	{
		try
		{
			Файл =
			Файл::Открыть
			(
				Путь,															// readonly uni_16_le * readonly Путь
				Доступ::Чтение_Атрибутов,										// readonly uint32 Доступ

				Совместный_Доступ::Чтение |										// readonly uint32 Совместный_Доступ
				Совместный_Доступ::Запись |
				Совместный_Доступ::Удаление,

				Способ_Открытия::Открыть_Файл_Только_Если_Он_Существует,		// readonly uint32 Способ_Открытия
				Флаги::Семантика_Бэкапа											// readonly uint32 Флаги_И_Атрибуты
			);
		}
		catch (readonly Файл_Не_Существует &)
		{
			return false;
		}




		Framework::BY_HANDLE_FILE_INFORMATION
		Информация_О_Файле;




		readonly
		Framework::BOOL
		Результат =
		Framework::GetFileInformationByHandle
		(
			Файл->Описатель,		// [in]  HANDLE                       hFile
			&Информация_О_Файле		// [out] LPBY_HANDLE_FILE_INFORMATION lpFileInformation
		);




		if (!Результат)
		{
			Исключение_Файла Исключение_Файла;

			Исключение_Файла.Сообщение = L"Ошибка в GetFileInformationByHandle()";

			Исключение_Файла.GetLastError = Framework::GetLastError();

			Исключение_Файла.Параметры_Указатели[0] = Файл->Описатель;

			Исключение_Файла.Параметры_Указатели[1] = &Информация_О_Файле;

			Исключение_Файла.Файл = __FILEW__;

			Исключение_Файла.Номер_Строки = __LINE__;

			throw Исключение_Файла;
		}




		Закрыть_Файл();




		if (Информация_О_Файле.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
		{
			// Не существует - это не файл, а папка

			return false;
		}
		else
		{
			// Файл существует

			return true;
		}
	}
	catch (...)
	{
		Закрыть_Файл();

		throw;
	}
}




bool
Файл::Существует_Ли_Папка(readonly uni_16_le * readonly Путь)
{
	if (Путь == null)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Путь == null";

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}




	::Файл *
	Файл =
	null;




	#define Закрыть_Файл()				\
		if (Файл != null)				\
		{								\
			::Файл::Закрыть(Файл);		\
		}								\




	try
	{
		try
		{
			Файл =
			Файл::Открыть
			(
				Путь,															// readonly uni_16_le * readonly Путь
				Доступ::Чтение_Атрибутов,										// readonly uint32 Доступ

				Совместный_Доступ::Чтение |										// readonly uint32 Совместный_Доступ
				Совместный_Доступ::Запись |
				Совместный_Доступ::Удаление,

				Способ_Открытия::Открыть_Файл_Только_Если_Он_Существует,		// readonly uint32 Способ_Открытия
				Флаги::Семантика_Бэкапа											// readonly uint32 Флаги_И_Атрибуты
			);
		}
		catch (readonly Файл_Не_Существует &)
		{
			return false;
		}




		Framework::BY_HANDLE_FILE_INFORMATION
		Информация_О_Файле;




		readonly
		Framework::BOOL
		Результат =
		Framework::GetFileInformationByHandle
		(
			Файл->Описатель,		// [in]  HANDLE                       hFile
			&Информация_О_Файле		// [out] LPBY_HANDLE_FILE_INFORMATION lpFileInformation
		);




		if (!Результат)
		{
			Исключение_Файла Исключение_Файла;

			Исключение_Файла.Сообщение = L"Ошибка в GetFileInformationByHandle()";

			Исключение_Файла.GetLastError = Framework::GetLastError();

			Исключение_Файла.Параметры_Указатели[0] = Файл->Описатель;

			Исключение_Файла.Параметры_Указатели[1] = &Информация_О_Файле;

			Исключение_Файла.Файл = __FILEW__;

			Исключение_Файла.Номер_Строки = __LINE__;

			throw Исключение_Файла;
		}




		Закрыть_Файл();




		if (Информация_О_Файле.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
		{
			// Папка существует

			return true;
		}
		else
		{
			// Папка не существует - это не папка, а файл

			return false;
		}
	}
	catch (...)
	{
		Закрыть_Файл();

		throw;
	}
}




proc
Файл::Удалить_Файл(readonly uni_16_le * readonly Путь)
{
	if (Путь == null)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Путь == null";

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}




	readonly
	Framework::BOOL
	Результат =
	Framework::DeleteFileW(Путь);

	if (Результат)
	{
		return;
	}




	readonly
	Framework::DWORD
	Последняя_Ошибка =
	Framework::GetLastError();

	if (Последняя_Ошибка == ERROR_FILE_NOT_FOUND ||
		Последняя_Ошибка == ERROR_PATH_NOT_FOUND)
	{
		return;
	}




	Исключение_Файла Исключение_Файла;

	Исключение_Файла.Сообщение = L"Ошибка в DeleteFileW()";

	Исключение_Файла.GetLastError = Framework::GetLastError();

	Исключение_Файла.Параметры_Uni_16_Le[0] = Путь;

	Исключение_Файла.Файл = __FILEW__;

	Исключение_Файла.Номер_Строки = __LINE__;

	throw Исключение_Файла;
}




proc
Файл::Переместить_Файл_Или_Папку_Вместе_С_Содержимым
(
	readonly uni_16_le * readonly Существующий_Путь,
	readonly uni_16_le * readonly Новый_Путь
)
{
	if (Существующий_Путь == null)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Существующий_Путь == null";

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}

	if (Новый_Путь == null)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Новый_Путь == null";

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}




	readonly
	Framework::BOOL
	Результат =
	Framework::MoveFileW
	(
		Существующий_Путь,
		Новый_Путь
	);

	if (Результат)
	{
		return;
	}




	Исключение_Файла Исключение_Файла;

	Исключение_Файла.Сообщение = L"Ошибка в MoveFileW()";

	Исключение_Файла.GetLastError = Framework::GetLastError();

	Исключение_Файла.Параметры_Uni_16_Le[0] = Существующий_Путь;

	Исключение_Файла.Параметры_Uni_16_Le[1] = Новый_Путь;

	Исключение_Файла.Файл = __FILEW__;

	Исключение_Файла.Номер_Строки = __LINE__;

	throw Исключение_Файла;
}




proc
Файл::Создать_Папку_Если_Она_Не_Существует(readonly uni_16_le * readonly Путь)
{
	if (Путь == null)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Путь == null";

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}




	readonly
	Framework::BOOL
	Результат =
	Framework::CreateDirectoryW
	(
		Путь,		// [in]           LPCWSTR               lpPathName
		null		// [in, optional] LPSECURITY_ATTRIBUTES lpSecurityAttributes
	);




	if (!Результат)
	{
		readonly
		Framework::DWORD
		Последняя_Ошибка =
		Framework::GetLastError();




		if (Последняя_Ошибка == ERROR_ALREADY_EXISTS)
		{
			readonly
			bool
			Папка_Существует =
			Существует_Ли_Папка(Путь);




			if (Папка_Существует == true)
			{
				return;
			}




			readonly
			bool
			Файл_Существует =
			Существует_Ли_Файл(Путь);




			if (Файл_Существует == true)
			{
				Исключение_Файла Исключение_Файла;

				Исключение_Файла.Сообщение = L"Такой путь существует, но это не папка, а файл";

				Исключение_Файла.GetLastError = Последняя_Ошибка;

				Исключение_Файла.Параметры_Uni_16_Le[0] = Путь;

				Исключение_Файла.Файл = __FILEW__;

				Исключение_Файла.Номер_Строки = __LINE__;

				throw Исключение_Файла;
			}
		}




		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Ошибка в CreateDirectoryW()";

		Исключение_Файла.GetLastError = Последняя_Ошибка;

		Исключение_Файла.Параметры_Uni_16_Le[0] = Путь;

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}
}




proc
Файл::Установить_Текущую_Папку(readonly uni_16_le * readonly Путь)
{
	if (Путь == null)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Путь == null";

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}




	readonly
	Framework::BOOL
	Результат =
	Framework::SetCurrentDirectoryW(Путь);




	if (!Результат)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Ошибка в SetCurrentDirectoryW()";

		Исключение_Файла.GetLastError = Framework::GetLastError();

		Исключение_Файла.Параметры_Uni_16_Le[0] = Путь;

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}
}




proc
Файл::Найти
(
	readonly uni_16_le * Фильтр,
	readonly Обработчик_Найденного_Файла Обработчик_Найденного_Файла
)
{
	if (Фильтр == null)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Фильтр == null";

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}

	if (Обработчик_Найденного_Файла == null)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Обработчик_Найденного_Файла == null";

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}




	Framework::HANDLE
	Описатель_Поиска =
	Недействительный_Описатель;




	#define Освободить_Описатель_Поиска()										\
		if (Описатель_Поиска != Недействительный_Описатель)						\
		{																		\
			readonly															\
			Framework::BOOL														\
			Результат =															\
			Framework::FindClose(Описатель_Поиска);								\
																				\
			if (!Результат)														\
			{																	\
				Исключение_Файла Исключение_Файла;								\
																				\
				Исключение_Файла.Сообщение = L"Ошибка в FindClose()";			\
																				\
				Исключение_Файла.GetLastError = Framework::GetLastError();		\
																				\
				Исключение_Файла.Параметры_Указатели[0] = Описатель_Поиска;		\
																				\
				Исключение_Файла.Файл = __FILEW__;								\
																				\
				Исключение_Файла.Номер_Строки = __LINE__;						\
																				\
				throw Исключение_Файла;											\
			}																	\
		}																		\




	try
	{
		Framework::WIN32_FIND_DATAW
		Find_Data;




		Описатель_Поиска =
		FindFirstFileW
		(
			Фильтр,
			&Find_Data
		);




		if (Описатель_Поиска == Недействительный_Описатель)
		{
			readonly
			Framework::DWORD
			Последняя_Ошибка =
			Framework::GetLastError();




			if (Последняя_Ошибка == ERROR_FILE_NOT_FOUND)
			{
				return;
			}




			Исключение_Файла Исключение_Файла;

			Исключение_Файла.Сообщение = L"Ошибка в FindFirstFileW()";

			Исключение_Файла.GetLastError = Framework::GetLastError();

			Исключение_Файла.Параметры_Uni_16_Le[0] = Фильтр;

			Исключение_Файла.Параметры_Указатели[0] = &Find_Data;

			Исключение_Файла.Файл = __FILEW__;

			Исключение_Файла.Номер_Строки = __LINE__;

			throw Исключение_Файла;
		}




		while (true)
		{
			/* To be sure that it is null-terminated */
			Find_Data.cFileName[MAX_PATH - 1] = 0;

			Файл::Информация_О_Найденном_Файле
			Информация_О_Найденном_Файле;

			Информация_О_Найденном_Файле.Имя = Find_Data.cFileName;

			if (Find_Data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
			{
				Информация_О_Найденном_Файле.Папка = true;
			}
			else
			{
				Информация_О_Найденном_Файле.Папка = false;
			}




			readonly
			bool
			Продолжить_Поиск =
			Обработчик_Найденного_Файла(&Информация_О_Найденном_Файле);




			if (Продолжить_Поиск == false)
			{
				Освободить_Описатель_Поиска();

				return;
			}




			readonly
			Framework::BOOL
			Результат =
			Framework::FindNextFileW
			(
				Описатель_Поиска,
				&Find_Data
			);




			if (!Результат)
			{
				readonly
				Framework::DWORD
				Последняя_Ошибка =
				Framework::GetLastError();




				if (Последняя_Ошибка == ERROR_NO_MORE_FILES)
				{
					Освободить_Описатель_Поиска();

					return;
				}




				Исключение_Файла Исключение_Файла;

				Исключение_Файла.Сообщение = L"Ошибка в FindNextFileW()";

				Исключение_Файла.GetLastError = Framework::GetLastError();

				Исключение_Файла.Параметры_Указатели[0] = Описатель_Поиска;

				Исключение_Файла.Параметры_Указатели[1] = &Find_Data;

				Исключение_Файла.Файл = __FILEW__;

				Исключение_Файла.Номер_Строки = __LINE__;

				throw Исключение_Файла;
			}
		}
	}
	catch (...)
	{
		Освободить_Описатель_Поиска();

		throw;
	}
}




proc
Файл::Comm_Set_State(readonly Comm_Control_Block * readonly Control_Block)
{
	if (Описатель == Недействительный_Описатель)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Описатель == Недействительный_Описатель";

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}

	if (Control_Block == null)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Control_Block == null";

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}




	Framework::DCB
	Framework_Control_Block;

	Память::Обнулить(&Framework_Control_Block, length(Framework_Control_Block));




	Framework_Control_Block.DCBlength = length(Framework_Control_Block);
	Framework_Control_Block.BaudRate = Control_Block->baud_rate;

	if (Control_Block->binary) Framework_Control_Block.fBinary = TRUE;
	if (Control_Block->check_parity) Framework_Control_Block.fParity = TRUE;
	if (Control_Block->outx_cts_flow) Framework_Control_Block.fOutxCtsFlow = TRUE;
	if (Control_Block->outx_dsr_flow) Framework_Control_Block.fOutxDsrFlow = TRUE;

	Framework_Control_Block.fDtrControl = Control_Block->Dtr_Control;

	if (Control_Block->dsr_sensitivity) Framework_Control_Block.fDsrSensitivity = TRUE;
	if (Control_Block->tx_continue_on_x_off) Framework_Control_Block.fTXContinueOnXoff = TRUE;
	if (Control_Block->out_x) Framework_Control_Block.fOutX = TRUE;
	if (Control_Block->in_x) Framework_Control_Block.fInX = TRUE;
	if (Control_Block->use_error_char) Framework_Control_Block.fErrorChar = TRUE;
	if (Control_Block->discard_null_bytes) Framework_Control_Block.fNull = TRUE;

	Framework_Control_Block.fRtsControl = Control_Block->Rts_Control;

	if (Control_Block->abort_on_error) Framework_Control_Block.fAbortOnError = TRUE;

	Framework_Control_Block.fDummy2 = 0;
	Framework_Control_Block.wReserved = 0;

	Framework_Control_Block.XonLim = Control_Block->x_on_limit;
	Framework_Control_Block.XoffLim = Control_Block->x_off_limit;
	Framework_Control_Block.ByteSize = Control_Block->byte_length;
	Framework_Control_Block.Parity = Control_Block->Parity;
	Framework_Control_Block.StopBits = Control_Block->Stop_Bits;
	Framework_Control_Block.XonChar = Control_Block->x_on_char;
	Framework_Control_Block.XoffChar = Control_Block->x_off_char;
	Framework_Control_Block.ErrorChar = Control_Block->error_char;
	Framework_Control_Block.EofChar = Control_Block->end_char;
	Framework_Control_Block.EvtChar = Control_Block->event_char;

	Framework_Control_Block.wReserved1 = 0;




	readonly
	Framework::BOOL
	Результат =
	Framework::SetCommState
	(
		Описатель,
		&Framework_Control_Block
	);




	if (!Результат)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Ошибка в SetCommState()";

		Исключение_Файла.GetLastError = Framework::GetLastError();

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}
}




proc
Файл::Comm_Set_Timeouts
(
	readonly uint32 read_interval,
	readonly uint32 read_total_multiplier,
	readonly uint32 read_total_readonlyant,
	readonly uint32 write_total_multiplier,
	readonly uint32 write_total_readonlyant
)
{
	if (Описатель == Недействительный_Описатель)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Описатель == Недействительный_Описатель";

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}




	Framework::COMMTIMEOUTS timeouts;
	timeouts.ReadIntervalTimeout = read_interval;
	timeouts.ReadTotalTimeoutMultiplier = read_total_multiplier;
	timeouts.ReadTotalTimeoutConstant = read_total_readonlyant;
	timeouts.WriteTotalTimeoutMultiplier = write_total_multiplier;
	timeouts.WriteTotalTimeoutConstant = write_total_readonlyant;




	readonly
	Framework::BOOL
	Результат =
	Framework::SetCommTimeouts
	(
		Описатель,
		&timeouts
	);




	if (!Результат)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Ошибка в SetCommTimeouts()";

		Исключение_Файла.GetLastError = Framework::GetLastError();

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}
}




proc
Файл::Comm_Setup_Buffers
(
	readonly uint32 input,
	readonly uint32 output
)
{
	if (Описатель == Недействительный_Описатель)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Описатель == Недействительный_Описатель";

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}




	readonly
	Framework::BOOL
	Результат =
	Framework::SetupComm
	(
		Описатель,
		input,
		output
	);




	if (!Результат)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Ошибка в SetupComm()";

		Исключение_Файла.GetLastError = Framework::GetLastError();

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}
}




proc
Файл::Comm_Purge(readonly uint32 flags)
{
	if (Описатель == Недействительный_Описатель)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Описатель == Недействительный_Описатель";

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}




	readonly
	Framework::BOOL
	Результат =
	Framework::PurgeComm(Описатель, flags);




	if (!Результат)
	{
		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Ошибка в PurgeComm()";

		Исключение_Файла.GetLastError = Framework::GetLastError();

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}
}
