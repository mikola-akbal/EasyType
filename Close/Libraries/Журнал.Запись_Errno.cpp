namespace
Фреймворк
{
	#define _CRT_SECURE_NO_WARNINGS

	#define _CRT_NON_CONFORMING_SWPRINTFS




	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif




	#ifndef Errno_H

		#define Errno_H

		#include <errno.h>

	#endif
}




#include "Журнал.h"




namespace
Журнал
{
	/// <summary>
	/// Если код Errno известен, возвращает указатель на мнемонику Errno.
	/// Если код Errno не известен, возвращает null.
	/// </summary>
	static
	readonly
	ascii7 *
	Мнемоника_Errno(readonly int Errno)
	{
		branch(Errno)
		{
			equal 1 : return "EPERM";

			equal 2 : return "ENOENT";

			equal 3 : return "ESRCH";

			equal 4 : return "EINTR";

			equal 5 : return "EIO";

			equal 6 : return "ENXIO";

			equal 7 : return "E2BIG";

			equal 8 : return "ENOEXEC";

			equal 9 : return "EBADF";

			equal 10 : return "ECHILD";

			equal 11 : return "EAGAIN";

			equal 12 : return "ENOMEM";

			equal 13 : return "EACCES";

			equal 14 : return "EFAULT";

			equal 16 : return "EBUSY";

			equal 17 : return "EEXIST";

			equal 18 : return "EXDEV";

			equal 19 : return "ENODEV";

			equal 20 : return "ENOTDIR";

			equal 21 : return "EISDIR";

			equal 22 : return "EINVAL";

			equal 23 : return "ENFILE";

			equal 24 : return "EMFILE";

			equal 25 : return "ENOTTY";

			equal 27 : return "EFBIG";

			equal 28 : return "ENOSPC";

			equal 29 : return "ESPIPE";

			equal 30 : return "EROFS";

			equal 31 : return "EMLINK";

			equal 32 : return "EPIPE";

			equal 33 : return "EDOM";

			equal 34 : return "ERANGE";

			equal 36 : return "EDEADLK";

			equal 38 : return "ENAMETOOLONG";

			equal 39 : return "ENOLCK";

			equal 40 : return "ENOSYS";

			equal 41 : return "ENOTEMPTY";

			equal 42 : return "EILSEQ";

			equal 80 : return "STRUNCATE";

			equal 100 : return "EADDRINUSE";

			equal 101 : return "EADDRNOTAVAIL";

			equal 102 : return "EAFNOSUPPORT";

			equal 103 : return "EALREADY";

			equal 104 : return "EBADMSG";

			equal 105 : return "ECANCELED";

			equal 106 : return "ECONNABORTED";

			equal 107 : return "ECONNREFUSED";

			equal 108 : return "ECONNRESET";

			equal 109 : return "EDESTADDRREQ";

			equal 110 : return "EHOSTUNREACH";

			equal 111 : return "EIDRM";

			equal 112 : return "EINPROGRESS";

			equal 113 : return "EISCONN";

			equal 114 : return "ELOOP";

			equal 115 : return "EMSGSIZE";

			equal 116 : return "ENETDOWN";

			equal 117 : return "ENETRESET";

			equal 118 : return "ENETUNREACH";

			equal 119 : return "ENOBUFS";

			equal 120 : return "ENODATA";

			equal 121 : return "ENOLINK";

			equal 122 : return "ENOMSG";

			equal 123 : return "ENOPROTOOPT";

			equal 124 : return "ENOSR";

			equal 125 : return "ENOSTR";

			equal 126 : return "ENOTCONN";

			equal 127 : return "ENOTRECOVERABLE";

			equal 128 : return "ENOTSOCK";

			equal 129 : return "ENOTSUP";

			equal 130 : return "EOPNOTSUPP";

			equal 131 : return "EOTHER";

			equal 132 : return "EOVERFLOW";

			equal 133 : return "EOWNERDEAD";

			equal 134 : return "EPROTO";

			equal 135 : return "EPROTONOSUPPORT";

			equal 136 : return "EPROTOTYPE";

			equal 137 : return "ETIME";

			equal 138 : return "ETIMEDOUT";

			equal 139 : return "ETXTBSY";

			equal 140 : return "EWOULDBLOCK";

			other: return null;
		}
	}




	/// <summary>
	/// Если сообщение Errno известно, возвращает указатель на сообщение Errno.
	/// Если сообщение Errno не известно, возвращает null.
	/// </summary>
	static
	readonly
	ascii7 *
	Сообщение_Errno(readonly int Errno)
	{
		branch(Errno)
		{
			equal 0 : return "No error";

			equal 1 : return "Operation not permitted";

			equal 2 : return "No such file or directory. The specified file or directory doesn't exist or can't be found. This message can occur whenever a specified file doesn't exist or a component of a path doesn't specify an existing directory.";

			equal 3 : return "No such process";

			equal 4 : return "Interrupted function";

			equal 5 : return "Input/output error";

			equal 6 : return "No such device or address";

			equal 7 : return "Argument list too long";

			equal 8 : return "Exec format error. An attempt was made to execute a file that isn't executable or that has an invalid executable-file format.";

			equal 9 : return "Bad file number. There are two possible causes: 1) The specified file descriptor isn't a valid value or doesn't refer to an open file. 2) An attempt was made to write to a file or device opened for read-only access.";

			equal 10 : return "No spawned processes";

			equal 11 : return "No more processes or not enough memory or maximum nesting level reached. An attempt to create a new process failed because there are no more process slots, or there isn't enough memory, or the maximum nesting level has been reached.";

			equal 12 : return "Not enough memory is available for the attempted operator. For example, this message can occur when insufficient memory is available to execute a child process, or when the allocation request in a _getcwd call can't be satisfied.";

			equal 13 : return "Permission denied. The file's permission setting doesn't allow the specified access. An attempt was made to access a file (or, in some cases, a directory) in a way that's incompatible with the file's attributes.\r\n\r\nFor example, the error can occur when an attempt is made to read from a file that isn't open. Or, on an attempt to open an existing read-only file for writing, or to open a directory instead of a file. Under MS-DOS operating system versions 3.0 and later, EACCES may also indicate a locking or sharing violation.\r\n\r\nThe error can also occur in an attempt to rename a file or directory or to remove an existing directory.";

			equal 14 : return "Bad address";

			equal 15 : return "Unknown error";

			equal 16 : return "Device or resource busy";

			equal 17 : return "Files exists. An attempt has been made to create a file that already exists. For example, the _O_CREAT and _O_EXCL flags are specified in an _open call, but the named file already exists.";

			equal 18 : return "Cross-device link. An attempt was made to move a file to a different device (using the rename function).";

			equal 19 : return "No such device";

			equal 20 : return "Not a directory";

			equal 21 : return "Is a directory";

			equal 22 : return "Invalid argument. An invalid value was given for one of the arguments to a function. For example, the value given for the origin when positioning a file pointer (by a call to fseek) is before the beginning of the file.";

			equal 23 : return "Too many files open in system";

			equal 24 : return "Too many open files. No more file descriptors are available, so no more files can be opened.";

			equal 25 : return "Inappropriate I/O control operation";

			equal 26 : return "Unknown error";

			equal 27 : return "File too large";

			equal 28 : return "No space left on device. No more space for writing is available on the device (for example, when the disk is full).";

			equal 29 : return "Invalid seek";

			equal 30 : return "Read only file system";

			equal 31 : return "Too many links";

			equal 32 : return "Broken pipe";

			equal 33 : return "Math argument. The argument to a math function isn't in the domain of the function.";

			equal 34 : return "Result too large. An argument to a math function is too large, resulting in partial or total loss of significance in the result. This error can also occur in other functions when an argument is larger than expected (for example, when the buffer argument to _getcwd is longer than expected).";

			equal 35 : return "Unknown error";

			equal 36 : return "Resource deadlock would occur";

			equal 37 : return "Unknown error";

			equal 38 : return "Filename too long";

			equal 39 : return "No locks available";

			equal 40 : return "Function not supported";

			equal 41 : return "Directory not empty";

			equal 42 : return "Illegal sequence of bytes (for example, in an MBCS string)";

			equal 80 : return "A string copy or concatenation resulted in a truncated string. See _TRUNCATE.";

			// The following values are supported for compatibility with POSIX:

			equal 100 : return "Address in use";

			equal 101 : return "Address not available";

			equal 102 : return "Address family not supported";

			equal 103 : return "Connection already in progress";

			equal 104 : return "Bad message";

			equal 105 : return "Operation canceled";

			equal 106 : return "Connection aborted";

			equal 107 : return "Connection refused";

			equal 108 : return "Connection reset";

			equal 109 : return "Destination address required";

			equal 110 : return "Host unreachable";

			equal 111 : return "Identifier removed";

			equal 112 : return "Operation in progress";

			equal 113 : return "Already connected";

			equal 114 : return "Too many symbolic link levels";

			equal 115 : return "Message size";

			equal 116 : return "Network down";

			equal 117 : return "Network reset";

			equal 118 : return "Network unreachable";

			equal 119 : return "No buffer space";

			equal 120 : return "No message available";

			equal 121 : return "No link";

			equal 122 : return "No message";

			equal 123 : return "No protocol option";

			equal 124 : return "No stream resources";

			equal 125 : return "Not a stream";

			equal 126 : return "Not connected";

			equal 127 : return "State not recoverable";

			equal 128 : return "Not a socket";

			equal 129 : return "Not supported";

			equal 130 : return "Operation not supported";

			equal 131 : return "Other";

			equal 132 : return "Value too large";

			equal 133 : return "Owner dead";

			equal 134 : return "Protocol error";

			equal 135 : return "Protocol not supported";

			equal 136 : return "Wrong protocol type";

			equal 137 : return "Stream timeout";

			equal 138 : return "Timed out";

			equal 139 : return "Text file busy";

			equal 140 : return "Operation would block";

			other: return null;
		}
	}




	proc
	Запись_Errno(readonly int Errno)
	{
		try
		{
			Запись(L"Errno = ", Errno);




			readonly
			ascii7 *
			readonly
			Мнемоника =
			Мнемоника_Errno(Errno);




			if (Мнемоника != null)
			{
				Запись(L"Мнемоника Errno = ", Мнемоника);
			}




			readonly
			uni_16_le *
			readonly
			Системное_Сообщение =
			Фреймворк::_wcserror(Errno);




			bool
			Использовать_Системное_Сообщение =
			false;




			if (Системное_Сообщение != null)
			{
				readonly
				uint
				Длина_Системного_Сообщения =
				::Строка::Uni_16_Le::Длина_В_Символах(Системное_Сообщение);




				if (Длина_Системного_Сообщения > 0)
				{
					Использовать_Системное_Сообщение = true;
				}
			}




			if (Использовать_Системное_Сообщение == true)
			{
				// Копируем, потому что строка может быть перезаписана:
				// 
				// ... return a pointer to an error-message string,
				// in a thread-local storage buffer owned by the runtime.
				// Later calls on the same thread can overwrite this string.




				readonly
				uint
				Длина_Буфера_В_Символах =
				2000;




				uni_16_le
				Буфер[Длина_Буфера_В_Символах];




				Буфер[0] = 0;




				::Строка::Uni_16_Le::Добавить_В_Конец
				(
					Буфер,							// uni_16_le * readonly Назначение
					Длина_Буфера_В_Символах,		// readonly uint Длина_Буфера_Назначения_В_Символах
					Системное_Сообщение				// readonly uni_16_le * readonly Добавить_В_Конец
				);




				Запись(L"Системное сообщение Errno = ", Буфер);
			}
			// Используем строку сообщения Errno из этого модуля
			else
			{
				readonly
				ascii7 *
				readonly
				Сообщение =
				Сообщение_Errno(Errno);




				if (Сообщение != null)
				{
					Запись(L"Сообщение Errno = ", Сообщение);
				}
			}
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}




	proc
	Запись_Errno()
	{
		try
		{
			readonly
			int
			Errno =
			*Фреймворк::_errno();




			Запись_Errno(Errno);
		}
		catch (...)
		{
			// Съедаем исключение
		}
	}
}
