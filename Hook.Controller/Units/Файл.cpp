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




namespace Файл
{
	/*	Windows: "_stat" functions in STATIC CRT have problems on Windows XP. Visual Studio Team sais: "This is not a bug".
		But they sets errno to EINVAL when file exists and arguments are correct. So, in fact, they don't work.
		Don't use it more. Use Windows functions instead.
	*/




	/*	Функция GetFileAttributesExW() имеет похожие проблемы.
		В частности, когда файл не существует, иногда возвращает ERROR_ALREADY_EXISTS.
		Видимо, неустраняемый баг Windows.
		От использования этой функции отказываемся.
	*/




	/// <summary>
	/// INVALID_HANDLE_VALUE
	/// </summary>
	/// 
	/// <remarks>
	/// The same with Framework::INVALID_HANDLE_VALUE
	/// that can not be used because of type HANDLE inside macro
	/// </remarks>
	#define INVALID_HANDLE_VALUE_ ((Framework::HANDLE)(sint)(-1))




	Описатель_Файла
	Открыть
	(
		readonly uni_16_le * readonly Путь,
		readonly uint32 Доступ,
		readonly uint32 Совместный_Доступ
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




		Framework::DWORD Creation_Disposition;

		// Если файл открывается только для чтения - он должен существовать
		if (Доступ == Доступ::Чтение)
		{
			Creation_Disposition = OPEN_EXISTING;
		}
		// Присутствует право записи - если файл не существует, он будет создан
		else
		{
			Creation_Disposition = OPEN_ALWAYS;
		}




		Framework::HANDLE
		Описатель_Файла =
		Framework::CreateFileW
		(
			Путь,						// [in]           LPCWSTR               lpFileName
			Доступ,						// [in]           DWORD                 dwDesiredAccess
			Совместный_Доступ,			// [in]           DWORD                 dwShareMode
			null,						// [in, optional] LPSECURITY_ATTRIBUTES lpSecurityAttributes
			Creation_Disposition,		// [in]           DWORD                 dwCreationDisposition
			FILE_ATTRIBUTE_NORMAL,		// [in]           DWORD                 dwFlagsAndAttributes
			null						// [in, optional] HANDLE                hTemplateFile
		);




		// В случае неудачи функция возвращает INVALID_HANDLE_VALUE

		if (Описатель_Файла == INVALID_HANDLE_VALUE_)
		{
			Исключение_Файла Исключение_Файла;

			Исключение_Файла.Сообщение = L"Ошибка в CreateFileW()";

			Исключение_Файла.GetLastError = Framework::GetLastError();

			Исключение_Файла.Файл = __FILEW__;

			Исключение_Файла.Номер_Строки = __LINE__;

			throw Исключение_Файла;
		}




		// CreateFileW() не должна возвращать null по той причине, что это указатель.
		// 
		// Для гарантии, исключаем этот случай.
		// 
		// Использующему коду удобно, чтобы null говорил о том, что файл ещё не открыт.

		if (Описатель_Файла == null)
		{
			Исключение_Файла Исключение_Файла;

			Исключение_Файла.Сообщение = L"CreateFileW() возвратила null - по идее, так быть не должно";

			Исключение_Файла.GetLastError = Framework::GetLastError();

			Исключение_Файла.Файл = __FILEW__;

			Исключение_Файла.Номер_Строки = __LINE__;

			throw Исключение_Файла;
		}




		return Описатель_Файла;
	}




	uint64
	Получить_Длину(readonly uni_16_le * readonly Путь)
	{
		if (Путь == null)
		{
			Исключение_Файла Исключение_Файла;

			Исключение_Файла.Сообщение = L"Путь == null";

			Исключение_Файла.Файл = __FILEW__;

			Исключение_Файла.Номер_Строки = __LINE__;

			throw Исключение_Файла;
		}




		Framework::HANDLE Описатель_Файла = INVALID_HANDLE_VALUE_;




		#define Закрыть_Файл()										\
			if (Описатель_Файла != INVALID_HANDLE_VALUE_ &&			\
				Описатель_Файла != null)							\
			{														\
				Закрыть(Описатель_Файла);							\
			}														\




		try
		{
			Описатель_Файла =
			Framework::CreateFileW
			(
				Путь,						// [in]           LPCWSTR               lpFileName
				FILE_READ_ATTRIBUTES,		// [in]           DWORD                 dwDesiredAccess

				FILE_SHARE_READ ||			// [in]           DWORD                 dwShareMode
				FILE_SHARE_WRITE ||
				FILE_SHARE_DELETE,

				null,						// [in, optional] LPSECURITY_ATTRIBUTES lpSecurityAttributes
				OPEN_EXISTING,				// [in]           DWORD                 dwCreationDisposition
				0,							// [in]           DWORD                 dwFlagsAndAttributes
				null						// [in, optional] HANDLE                hTemplateFile
			);

			if (Описатель_Файла == INVALID_HANDLE_VALUE_)
			{
				Framework::DWORD Последняя_Ошибка = Framework::GetLastError();

				if (Последняя_Ошибка == ERROR_FILE_NOT_FOUND ||
					Последняя_Ошибка == ERROR_PATH_NOT_FOUND)
				{
					Файл_Не_Существует Файл_Не_Существует;

					Файл_Не_Существует.Параметры_Uni_16_Le[0] = Путь;

					Файл_Не_Существует.Файл = __FILEW__;

					Файл_Не_Существует.Номер_Строки = __LINE__;

					throw Файл_Не_Существует;
				}




				Исключение_Файла Исключение_Файла;

				Исключение_Файла.Сообщение = L"Ошибка в CreateFileW()";

				Исключение_Файла.GetLastError = Framework::GetLastError();

				Исключение_Файла.Параметры_Uni_16_Le[0] = Путь;

				Исключение_Файла.Файл = __FILEW__;

				Исключение_Файла.Номер_Строки = __LINE__;

				throw Исключение_Файла;
			}

			if (Описатель_Файла == null)
			{
				Исключение_Файла Исключение_Файла;

				Исключение_Файла.Сообщение = L"CreateFileW() вернула null - по идее, так быть не должно";

				Исключение_Файла.GetLastError = Framework::GetLastError();

				Исключение_Файла.Параметры_Uni_16_Le[0] = Путь;

				Исключение_Файла.Файл = __FILEW__;

				Исключение_Файла.Номер_Строки = __LINE__;

				throw Исключение_Файла;
			}




			uint64 Длина = Получить_Длину(Описатель_Файла);




			Закрыть_Файл();




			return Длина;
		}
		catch (...)
		{
			Закрыть_Файл();

			throw;
		}
	}




	uint64
	Получить_Длину(readonly Описатель_Файла Описатель_Файла)
	{
		Framework::LARGE_INTEGER Длина_LARGE_INTEGER;




		Framework::BOOL
		Результат =
		Framework::GetFileSizeEx
		(
			Описатель_Файла,
			&Длина_LARGE_INTEGER
		);

		if (!Результат)
		{
			Исключение_Файла Исключение_Файла;

			Исключение_Файла.Сообщение = L"Ошибка в GetFileSizeEx()";

			Исключение_Файла.GetLastError = Framework::GetLastError();

			Исключение_Файла.Параметры_Uint64[0] = (uint64)Описатель_Файла;

			Исключение_Файла.Файл = __FILEW__;

			Исключение_Файла.Номер_Строки = __LINE__;

			throw Исключение_Файла;
		}




		uint64 Длина = (uint64)Длина_LARGE_INTEGER.QuadPart;

		return Длина;
	}




	proc
	Установить_Позицию
	(
		readonly Описатель_Файла Описатель_Файла,
		readonly uint32 Отсчёт_Смещения,
		readonly int64 Смещение
	)
	{
		Framework::LARGE_INTEGER Смещение_LARGE_INTEGER;

		Смещение_LARGE_INTEGER.QuadPart = Смещение;




		Framework::BOOL Результат = Framework::SetFilePointerEx
		(
			Описатель_Файла,			// [in]            HANDLE         hFile
			Смещение_LARGE_INTEGER,		// [in]            LARGE_INTEGER  liDistanceToMove
			null,						// [out, optional] PLARGE_INTEGER lpNewFilePointer
			Отсчёт_Смещения				// [in]            DWORD          dwMoveMethod
		);

		if (Результат)
		{
			return;
		}




		Исключение_Файла Исключение_Файла;

		Исключение_Файла.Сообщение = L"Ошибка в SetFilePointerEx()";

		Исключение_Файла.GetLastError = Framework::GetLastError();

		Исключение_Файла.Параметры_Uint64[0] = (uint64)Описатель_Файла;

		Исключение_Файла.Параметры_Uint64[1] = Отсчёт_Смещения;

		Исключение_Файла.Параметры_Uint64[2] = (uint64)Смещение;

		Исключение_Файла.Файл = __FILEW__;

		Исключение_Файла.Номер_Строки = __LINE__;

		throw Исключение_Файла;
	}




	proc
	Установить_Длину
	(
		readonly Описатель_Файла Описатель_Файла,
		readonly uint64 Длина
	)
	{
		Установить_Позицию
		(
			Описатель_Файла,						// readonly Описатель_Файла Файл
			Файл::Отсчёт_Смещения::От_Начала,		// readonly Отсчёт_Смещения_В_Файле Отсчёт_Смещения_В_Файле
			Длина									// readonly int64 Смещение
		);




		Framework::BOOL Результат = Framework::SetEndOfFile(Описатель_Файла);

		if (!Результат)
		{
			Исключение_Файла Исключение_Файла;

			Исключение_Файла.Сообщение = L"Ошибка в SetEndOfFile()";

			Исключение_Файла.GetLastError = Framework::GetLastError();

			Исключение_Файла.Параметры_Указатели[0] = Описатель_Файла;

			Исключение_Файла.Параметры_Uint64[0] = Длина;

			Исключение_Файла.Файл = __FILEW__;

			Исключение_Файла.Номер_Строки = __LINE__;

			throw Исключение_Файла;
		}
	}




	uint32
	Прочитать
	(
		readonly Описатель_Файла Описатель_Файла,
		byte * readonly Буфер,
		readonly uint32 Длина
	)
	{
		Framework::DWORD Количество_Прочитанных_Байт;




		Framework::BOOL Результат = Framework::ReadFile
		(
			Описатель_Файла,				// [in]                HANDLE       hFile
			Буфер,							// [out]               LPVOID       lpBuffer
			Длина,							// [in]                DWORD        nNumberOfBytesToRead
			&Количество_Прочитанных_Байт,	// [out, optional]     LPDWORD      lpNumberOfBytesRead
			null							// [in, out, optional] LPOVERLAPPED lpOverlapped
		);

		if (!Результат)
		{
			Исключение_Файла Исключение_Файла;

			Исключение_Файла.Сообщение = L"Ошибка в ReadFile()";

			Исключение_Файла.GetLastError = Framework::GetLastError();

			Исключение_Файла.Параметры_Указатели[0] = Описатель_Файла;

			Исключение_Файла.Параметры_Указатели[1] = Буфер;

			Исключение_Файла.Параметры_Uint64[0] = Длина;

			Исключение_Файла.Файл = __FILEW__;

			Исключение_Файла.Номер_Строки = __LINE__;

			throw Исключение_Файла;
		}




		return Количество_Прочитанных_Байт;
	}




	proc
	Записать
	(
		readonly Описатель_Файла Описатель_Файла,
		readonly byte * readonly Буфер,
		readonly uint32 Длина
	)
	{
		Framework::DWORD Количество_Записанных_Байт;

		Framework::BOOL Результат = Framework::WriteFile
		(
			Описатель_Файла,
			Буфер,
			Длина,
			&Количество_Записанных_Байт,
			null
		);




		if (!Результат)
		{
			Исключение_Файла Исключение_Файла;

			Исключение_Файла.Сообщение = L"Ошибка в WriteFile()";

			Исключение_Файла.GetLastError = Framework::GetLastError();

			Исключение_Файла.Параметры_Uint64[0] = (uint64)Описатель_Файла;

			Исключение_Файла.Параметры_Uint64[1] = (uint64)(uint)Буфер;

			Исключение_Файла.Параметры_Uint64[2] = Длина;

			Исключение_Файла.Файл = __FILEW__;

			Исключение_Файла.Номер_Строки = __LINE__;

			throw Исключение_Файла;
		}




		if (Количество_Записанных_Байт != Длина)
		{
			Исключение_Файла Исключение_Файла;

			Исключение_Файла.Сообщение = L"Количество_Записанных_Байт != Длина";

			Исключение_Файла.GetLastError = Framework::GetLastError();

			Исключение_Файла.Параметры_Uint64[0] = Количество_Записанных_Байт;

			Исключение_Файла.Параметры_Uint64[1] = Длина;

			Исключение_Файла.Параметры_Указатели[0] = Описатель_Файла;

			Исключение_Файла.Параметры_Указатели[1] = Буфер;

			Исключение_Файла.Файл = __FILEW__;

			Исключение_Файла.Номер_Строки = __LINE__;

			throw Исключение_Файла;
		}
	}




	proc
	Закрыть(readonly Описатель_Файла Описатель_Файла)
	{
		Framework::BOOL Результат = Framework::CloseHandle(Описатель_Файла);

		if (!Результат)
		{
			Исключение_Файла Исключение_Файла;

			Исключение_Файла.Сообщение = L"Ошибка в CloseHandle()";

			Исключение_Файла.GetLastError = Framework::GetLastError();

			Исключение_Файла.Параметры_Uint64[0] = (uint64)Описатель_Файла;

			Исключение_Файла.Файл = __FILEW__;

			Исключение_Файла.Номер_Строки = __LINE__;

			throw Исключение_Файла;
		}
	}




	bool
	Существует_Ли_Файл(readonly uni_16_le * readonly Путь)
	{
		if (Путь == null)
		{
			Исключение_Файла Исключение_Файла;

			Исключение_Файла.Сообщение = L"Путь == null";

			Исключение_Файла.Файл = __FILEW__;

			Исключение_Файла.Номер_Строки = __LINE__;

			throw Исключение_Файла;
		}




		Framework::HANDLE Описатель_Файла = INVALID_HANDLE_VALUE_;




		#define Закрыть_Файл()										\
			if (Описатель_Файла != INVALID_HANDLE_VALUE_ &&			\
				Описатель_Файла != null)							\
			{														\
				Закрыть(Описатель_Файла);							\
			}														\




		try
		{
			Описатель_Файла =
			Framework::CreateFileW
			(
				Путь,										// [in]           LPCWSTR               lpFileName
				FILE_READ_ATTRIBUTES,						// [in]           DWORD                 dwDesiredAccess

				FILE_SHARE_READ ||							// [in]           DWORD                 dwShareMode
				FILE_SHARE_WRITE ||
				FILE_SHARE_DELETE,

				null,										// [in, optional] LPSECURITY_ATTRIBUTES lpSecurityAttributes
				OPEN_EXISTING,								// [in]           DWORD                 dwCreationDisposition

				// Требуется для открытия папки
				FILE_FLAG_BACKUP_SEMANTICS,					// [in]           DWORD                 dwFlagsAndAttributes

				null										// [in, optional] HANDLE                hTemplateFile
			);

			if (Описатель_Файла == INVALID_HANDLE_VALUE_)
			{
				Framework::DWORD Последняя_Ошибка = Framework::GetLastError();

				if (Последняя_Ошибка == ERROR_FILE_NOT_FOUND ||
					Последняя_Ошибка == ERROR_PATH_NOT_FOUND)
				{
					return false;
				}




				Исключение_Файла Исключение_Файла;

				Исключение_Файла.Сообщение = L"Ошибка в CreateFileW()";

				Исключение_Файла.GetLastError = Framework::GetLastError();

				Исключение_Файла.Параметры_Uni_16_Le[0] = Путь;

				Исключение_Файла.Файл = __FILEW__;

				Исключение_Файла.Номер_Строки = __LINE__;

				throw Исключение_Файла;
			}

			if (Описатель_Файла == null)
			{
				Исключение_Файла Исключение_Файла;

				Исключение_Файла.Сообщение = L"CreateFileW() вернула null - по идее, так быть не должно";

				Исключение_Файла.GetLastError = Framework::GetLastError();

				Исключение_Файла.Параметры_Uni_16_Le[0] = Путь;

				Исключение_Файла.Файл = __FILEW__;

				Исключение_Файла.Номер_Строки = __LINE__;

				throw Исключение_Файла;
			}




			Framework::BY_HANDLE_FILE_INFORMATION Информация_О_Файле;




			Framework::BOOL
			Результат =
			Framework::GetFileInformationByHandle
			(
				Описатель_Файла,		// [in]  HANDLE                       hFile
				&Информация_О_Файле		// [out] LPBY_HANDLE_FILE_INFORMATION lpFileInformation
			);

			if (Результат)
			{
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
			// Вызов GetFileInformationByHandle() не удался
			else
			{
				Исключение_Файла Исключение_Файла;

				Исключение_Файла.Сообщение = L"Ошибка в GetFileInformationByHandle()";

				Исключение_Файла.GetLastError = Framework::GetLastError();

				Исключение_Файла.Параметры_Указатели[0] = Описатель_Файла;

				Исключение_Файла.Параметры_Указатели[1] = &Информация_О_Файле;

				Исключение_Файла.Файл = __FILEW__;

				Исключение_Файла.Номер_Строки = __LINE__;

				throw Исключение_Файла;
			}
		}
		catch (...)
		{
			Закрыть_Файл();

			throw;
		}
	}




	bool
	Существует_Ли_Папка(readonly uni_16_le * readonly Путь)
	{
		if (Путь == null)
		{
			Исключение_Файла Исключение_Файла;

			Исключение_Файла.Сообщение = L"Путь == null";

			Исключение_Файла.Файл = __FILEW__;

			Исключение_Файла.Номер_Строки = __LINE__;

			throw Исключение_Файла;
		}




		Framework::HANDLE Описатель_Файла = INVALID_HANDLE_VALUE_;




		#define Закрыть_Файл()										\
			if (Описатель_Файла != INVALID_HANDLE_VALUE_ &&			\
				Описатель_Файла != null)							\
			{														\
				Закрыть(Описатель_Файла);							\
			}														\




		try
		{
			Описатель_Файла =
			Framework::CreateFileW
			(
				Путь,										// [in]           LPCWSTR               lpFileName
				FILE_READ_ATTRIBUTES,						// [in]           DWORD                 dwDesiredAccess

				FILE_SHARE_READ ||							// [in]           DWORD                 dwShareMode
				FILE_SHARE_WRITE ||
				FILE_SHARE_DELETE,

				null,										// [in, optional] LPSECURITY_ATTRIBUTES lpSecurityAttributes
				OPEN_EXISTING,								// [in]           DWORD                 dwCreationDisposition

				// Требуется для открытия папки
				FILE_FLAG_BACKUP_SEMANTICS,					// [in]           DWORD                 dwFlagsAndAttributes

				null										// [in, optional] HANDLE                hTemplateFile
			);

			if (Описатель_Файла == INVALID_HANDLE_VALUE_)
			{
				Framework::DWORD Последняя_Ошибка = Framework::GetLastError();

				if (Последняя_Ошибка == ERROR_FILE_NOT_FOUND ||
					Последняя_Ошибка == ERROR_PATH_NOT_FOUND)
				{
					return false;
				}




				Исключение_Файла Исключение_Файла;

				Исключение_Файла.Сообщение = L"Ошибка в CreateFileW()";

				Исключение_Файла.GetLastError = Framework::GetLastError();

				Исключение_Файла.Параметры_Uni_16_Le[0] = Путь;

				Исключение_Файла.Файл = __FILEW__;

				Исключение_Файла.Номер_Строки = __LINE__;

				throw Исключение_Файла;
			}

			if (Описатель_Файла == null)
			{
				Исключение_Файла Исключение_Файла;

				Исключение_Файла.Сообщение = L"CreateFileW() вернула null - по идее, так быть не должно";

				Исключение_Файла.GetLastError = Framework::GetLastError();

				Исключение_Файла.Параметры_Uni_16_Le[0] = Путь;

				Исключение_Файла.Файл = __FILEW__;

				Исключение_Файла.Номер_Строки = __LINE__;

				throw Исключение_Файла;
			}




			Framework::BY_HANDLE_FILE_INFORMATION Информация_О_Файле;




			Framework::BOOL
			Результат =
			Framework::GetFileInformationByHandle
			(
				Описатель_Файла,		// [in]  HANDLE                       hFile
				&Информация_О_Файле		// [out] LPBY_HANDLE_FILE_INFORMATION lpFileInformation
			);

			if (Результат)
			{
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
			// Вызов GetFileInformationByHandle() не удался
			else
			{
				Исключение_Файла Исключение_Файла;

				Исключение_Файла.Сообщение = L"Ошибка в GetFileInformationByHandle()";

				Исключение_Файла.GetLastError = Framework::GetLastError();

				Исключение_Файла.Параметры_Указатели[0] = Описатель_Файла;

				Исключение_Файла.Параметры_Указатели[1] = &Информация_О_Файле;

				Исключение_Файла.Файл = __FILEW__;

				Исключение_Файла.Номер_Строки = __LINE__;

				throw Исключение_Файла;
			}
		}
		catch (...)
		{
			Закрыть_Файл();

			throw;
		}
	}




	proc
	Удалить_Файл(readonly uni_16_le * readonly Путь)
	{
		Framework::BOOL Результат = Framework::DeleteFileW(Путь);

		if (Результат)
		{
			return;
		}




		Framework::DWORD Последняя_Ошибка = Framework::GetLastError();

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
	Переместить_Файл_Или_Папку_Вместе_С_Содержимым
	(
		readonly uni_16_le * readonly Существующий_Путь,
		readonly uni_16_le * readonly Новый_Путь
	)
	{
		Framework::BOOL Результат = Framework::MoveFileW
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
	Создать_Папку_Если_Она_Не_Существует(readonly uni_16_le * readonly Путь)
	{
		bool Папка_Существует = Существует_Ли_Папка(Путь);

		if (Папка_Существует == true)
		{
			return;
		}




		Framework::BOOL Результат = Framework::CreateDirectoryW
		(
			Путь,		// [in]           LPCWSTR               lpPathName
			null		// [in, optional] LPSECURITY_ATTRIBUTES lpSecurityAttributes
		);

		if (!Результат)
		{
			Framework::DWORD Последняя_Ошибка = Framework::GetLastError();




			if (Последняя_Ошибка == ERROR_ALREADY_EXISTS)
			{
				Папка_Существует = Существует_Ли_Папка(Путь);

				if (Папка_Существует == true)
				{
					return;
				}




				bool Файл_Существует = Существует_Ли_Файл(Путь);

				if (Файл_Существует == true)
				{
					Исключение_Файла Исключение_Файла;

					Исключение_Файла.Сообщение = L"Такой путь существует, но это не папка, а файл";

					Исключение_Файла.Параметры_Uni_16_Le[0] = Путь;

					Исключение_Файла.GetLastError = Последняя_Ошибка;

					Исключение_Файла.Файл = __FILEW__;

					Исключение_Файла.Номер_Строки = __LINE__;

					throw Исключение_Файла;
				}
			}




			Исключение_Файла Исключение_Файла;

			Исключение_Файла.Сообщение = L"Ошибка в CreateDirectoryW()";

			Исключение_Файла.GetLastError = Framework::GetLastError();

			Исключение_Файла.Параметры_Uni_16_Le[0] = Путь;

			Исключение_Файла.GetLastError = Последняя_Ошибка;

			Исключение_Файла.Файл = __FILEW__;

			Исключение_Файла.Номер_Строки = __LINE__;

			throw Исключение_Файла;
		}
	}




	proc
	Установить_Текущую_Папку(readonly uni_16_le * readonly Путь)
	{
		Framework::BOOL Результат = Framework::SetCurrentDirectoryW(Путь);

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




	bool
	files_find(readonly uni_16_le * folder, readonly uni_16_le * filter, readonly file_information_callback callback)
	{
		bool Результат = false;

		uni_16_le * Буфер = null;

		Framework::HANDLE Описатель_Поиска = INVALID_HANDLE_VALUE_;

		do
		{
			readonly uint Длина_Буфера_В_Символах = Строка::Uni_16_Le::Длина_В_Символах(folder) + Строка::Uni_16_Le::Длина_В_Символах(filter) + 1;

			Буфер = (uni_16_le *)Память::Выделить(Длина_Буфера_В_Символах * length(uni_16_le));




			Буфер[0] = 0;

			Строка::Uni_16_Le::Добавить_В_Конец
			(
				Буфер,						// uni_16_le * readonly Назначение
				Длина_Буфера_В_Символах,	// readonly uint Длина_Буфера_Назначения_В_Символах
				folder						// readonly uni_16_le * readonly Добавить_В_Конец
			);

			Строка::Uni_16_Le::Добавить_В_Конец
			(
				Буфер,						// uni_16_le * readonly Назначение
				Длина_Буфера_В_Символах,	// readonly uint Длина_Буфера_Назначения_В_Символах
				filter						// readonly uni_16_le * readonly Добавить_В_Конец
			);




			Framework::WIN32_FIND_DATAW find_data;

			Описатель_Поиска = FindFirstFileW(Буфер, &find_data);

			if (Описатель_Поиска == INVALID_HANDLE_VALUE_)
			{
				if (Framework::GetLastError() == ERROR_FILE_NOT_FOUND)
				{
					Результат = true;
					break;
				}




				Исключение_Файла Исключение_Файла;

				Исключение_Файла.Сообщение = L"Ошибка в FindFirstFileW()";

				Исключение_Файла.GetLastError = Framework::GetLastError();

				Исключение_Файла.Файл = __FILEW__;

				Исключение_Файла.Номер_Строки = __LINE__;

				throw Исключение_Файла;
			}




			while (true)
			{
				/* To be sure that it is null-terminated */
				find_data.cFileName[MAX_PATH - 1] = 0;

				file_information_structure file_information;
				file_information.file_name = find_data.cFileName;

				if (find_data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
				{
					file_information.is_folder = true;
				}
				else
				{
					file_information.is_folder = false;
				}




				if (!callback(&file_information))
				{
					Исключение_Файла Исключение_Файла;

					Исключение_Файла.Сообщение = L"Ошибка в callback()";

					Исключение_Файла.Файл = __FILEW__;

					Исключение_Файла.Номер_Строки = __LINE__;

					throw Исключение_Файла;
				}




				Framework::BOOL Результат = FindNextFileW(Описатель_Поиска, &find_data);

				if (!Результат)
				{
					if (Framework::GetLastError() == ERROR_NO_MORE_FILES)
					{
						break;
					}




					Исключение_Файла Исключение_Файла;

					Исключение_Файла.Сообщение = L"Ошибка в FindNextFileW()";

					Исключение_Файла.GetLastError = Framework::GetLastError();

					Исключение_Файла.Файл = __FILEW__;

					Исключение_Файла.Номер_Строки = __LINE__;

					throw Исключение_Файла;
				}
			}




			Результат = true;

		} while(false);




		if (Буфер != null)
		{
			Память::Освободить(Буфер);
		}




		if (Описатель_Поиска != INVALID_HANDLE_VALUE_)
		{
			if (!Framework::FindClose(Описатель_Поиска))
			{
				Исключение_Файла Исключение_Файла;

				Исключение_Файла.Сообщение = L"Ошибка в FindClose()";

				Исключение_Файла.GetLastError = Framework::GetLastError();

				Исключение_Файла.Файл = __FILEW__;

				Исключение_Файла.Номер_Строки = __LINE__;

				throw Исключение_Файла;
			}
		}




		return Результат;
	}




	bool
	comm_set_state(Описатель_Файла comm, readonly comm_control_block * control_block)
	{
		Framework::DCB windows_control_block;

		Память::Обнулить(&windows_control_block, length(windows_control_block));

		windows_control_block.DCBlength = length(windows_control_block);
		windows_control_block.BaudRate = control_block->baud_rate;

		if (control_block->binary) windows_control_block.fBinary = TRUE;
		if (control_block->check_parity) windows_control_block.fParity = TRUE;
		if (control_block->outx_cts_flow) windows_control_block.fOutxCtsFlow = TRUE;
		if (control_block->outx_dsr_flow) windows_control_block.fOutxDsrFlow = TRUE;

		windows_control_block.fDtrControl = control_block->dtr_control;

		if (control_block->dsr_sensitivity) windows_control_block.fDsrSensitivity = TRUE;
		if (control_block->tx_continue_on_x_off) windows_control_block.fTXContinueOnXoff = TRUE;
		if (control_block->out_x) windows_control_block.fOutX = TRUE;
		if (control_block->in_x) windows_control_block.fInX = TRUE;
		if (control_block->use_error_char) windows_control_block.fErrorChar = TRUE;
		if (control_block->discard_null_bytes) windows_control_block.fNull = TRUE;

		windows_control_block.fRtsControl = control_block->rts_control;

		if (control_block->abort_on_error) windows_control_block.fAbortOnError = TRUE;

		windows_control_block.fDummy2 = 0;
		windows_control_block.wReserved = 0;

		windows_control_block.XonLim = control_block->x_on_limit;
		windows_control_block.XoffLim = control_block->x_off_limit;
		windows_control_block.ByteSize = control_block->byte_length;
		windows_control_block.Parity = control_block->parity;
		windows_control_block.StopBits = control_block->stop_bits;
		windows_control_block.XonChar = control_block->x_on_char;
		windows_control_block.XoffChar = control_block->x_off_char;
		windows_control_block.ErrorChar = control_block->error_char;
		windows_control_block.EofChar = control_block->end_char;
		windows_control_block.EvtChar = control_block->event_char;

		windows_control_block.wReserved1 = 0;

		Framework::BOOL Результат = Framework::SetCommState(comm, &windows_control_block);

		if (!Результат)
		{
			Исключение_Файла Исключение_Файла;

			Исключение_Файла.Сообщение = L"Ошибка в SetCommState()";

			Исключение_Файла.GetLastError = Framework::GetLastError();

			Исключение_Файла.Файл = __FILEW__;

			Исключение_Файла.Номер_Строки = __LINE__;

			throw Исключение_Файла;
		}

		return true;
	}




	bool
	comm_set_timeouts(Описатель_Файла comm, readonly uint32 read_interval, readonly uint32 read_total_multiplier, readonly uint32 read_total_readonlyant, readonly uint32 write_total_multiplier, readonly uint32 write_total_readonlyant)
	{
		Framework::COMMTIMEOUTS timeouts;
		timeouts.ReadIntervalTimeout = read_interval;
		timeouts.ReadTotalTimeoutMultiplier = read_total_multiplier;
		timeouts.ReadTotalTimeoutConstant = read_total_readonlyant;
		timeouts.WriteTotalTimeoutMultiplier = write_total_multiplier;
		timeouts.WriteTotalTimeoutConstant = write_total_readonlyant;




		Framework::BOOL Результат = Framework::SetCommTimeouts(comm, &timeouts);

		if (!Результат)
		{
			Исключение_Файла Исключение_Файла;

			Исключение_Файла.Сообщение = L"Ошибка в SetCommTimeouts()";

			Исключение_Файла.GetLastError = Framework::GetLastError();

			Исключение_Файла.Файл = __FILEW__;

			Исключение_Файла.Номер_Строки = __LINE__;

			throw Исключение_Файла;
		}

		return true;
	}




	bool
	comm_setup_buffers(Описатель_Файла comm, readonly uint32 input, readonly uint32 output)
	{
		Framework::BOOL Результат = Framework::SetupComm(comm, input, output);

		if (!Результат)
		{
			Исключение_Файла Исключение_Файла;

			Исключение_Файла.Сообщение = L"Ошибка в SetupComm()";

			Исключение_Файла.GetLastError = Framework::GetLastError();

			Исключение_Файла.Файл = __FILEW__;

			Исключение_Файла.Номер_Строки = __LINE__;

			throw Исключение_Файла;
		}

		return true;
	}




	bool
	comm_purge(Описатель_Файла comm, readonly uint32 flags)
	{
		Framework::BOOL Результат = Framework::PurgeComm(comm, flags);

		if (!Результат)
		{
			Исключение_Файла Исключение_Файла;

			Исключение_Файла.Сообщение = L"Ошибка в PurgeComm()";

			Исключение_Файла.GetLastError = Framework::GetLastError();

			Исключение_Файла.Файл = __FILEW__;

			Исключение_Файла.Номер_Строки = __LINE__;

			throw Исключение_Файла;
		}

		return true;
	}
}
