#pragma once




#include "Generic.h"
#include "Исключение.h"




/// <summary>
/// Файл
/// </summary>
class
Файл
{
	/// <summary>
	/// Исключение Файла
	/// </summary>
	public:
	class
	Исключение : public ::Исключение
	{
		public:
		Исключение() : ::Исключение()
		{
			Имя_Типа = L"Файл::Исключение";
		}
	};




	/// <summary>
	/// Исключение, выбрасываемое в случае если файл не существует
	/// </summary>
	public:
	class
	Не_Существует : public Файл::Исключение
	{
		public:
		Не_Существует() : Файл::Исключение()
		{
			Имя_Типа = L"Файл::Не_Существует";

			Сообщение = L"Файл не существует";
		}
	};




	/// <summary>
	/// Доступ к файлу
	/// </summary>
	public:
	class
	Доступ
	{
		/// <summary>
		/// Доступ на чтение файла
		/// </summary>
		/// 
		/// <remarks>
		/// WinNT.h:
		/// 
		/// #define GENERIC_READ  (0x80000000L)
		/// </remarks>
		public:
		static
		readonly
		uint32
		Чтение =
		0x80000000;




		/// <summary>
		/// Доступ на запись в файл
		/// </summary>
		/// 
		/// <remarks>
		/// WinNT.h:
		/// 
		/// #define GENERIC_WRITE (0x40000000L)
		/// </remarks>
		public:
		static
		readonly
		uint32
		Запись =
		0x40000000;




		/// <summary>
		/// Доступ на чтение и запись в файл
		/// </summary>
		public:
		static
		readonly
		uint32
		Чтение_И_Запись =
		Чтение | Запись;




		/// <summary>
		/// Доступ на чтение атрибутов файла
		/// </summary>
		/// 
		/// <remarks>
		/// FILE_READ_ATTRIBUTES - 128 (0x80)
		/// </remarks>
		public:
		static
		readonly
		uint32
		Чтение_Атрибутов =
		0x00000080;
	};




	/// <summary>
	/// Совместный доступ к файлу
	/// </summary>
	public:
	class
	Совместный_Доступ
	{
		/// <summary>
		/// Совместный доступ к файлу отсутствует
		/// </summary>
		public:
		static
		readonly
		uint32
		Отсутствует =
		0x00000000;




		/// <summary>
		/// Совместный доступ на чтение файла
		/// </summary>
		/// 
		/// <remarks>
		/// WinNT.h:
		/// 
		/// #define FILE_SHARE_READ   0x00000001
		/// </remarks>
		public:
		static
		readonly
		uint32
		Чтение =
		0x00000001;




		/// <summary>
		/// Совместный доступ на запись в файл
		/// </summary>
		/// 
		/// <remarks>
		/// WinNT.h:
		/// 
		/// #define FILE_SHARE_WRITE  0x00000002
		/// </remarks>
		public:
		static
		readonly
		uint32
		Запись =
		0x00000002;




		/// <summary>
		/// Совместный доступ на удаление файла
		/// </summary>
		/// 
		/// <remarks>
		/// WinNT.h:
		/// 
		/// #define FILE_SHARE_DELETE 0x00000004
		/// </remarks>
		public:
		static
		readonly
		uint32
		Удаление =
		0x00000004;
	};




	/// <summary>
	/// Способ открытия файла
	/// </summary>
	public:
	class
	Способ_Открытия
	{
		/// <summary>
		/// Создать новый файл и открыть его, перезаписав его если он существует
		/// </summary>
		/// 
		/// <remarks>
		/// CREATE_ALWAYS.
		/// 
		/// Creates a new file, always.
		/// 
		/// If the specified file existsand is writable, the function overwrites the file,
		/// the function succeeds, and last - error code is set to ERROR_ALREADY_EXISTS(183).
		/// 
		/// If the specified file does not exist and is a valid path, a new file is created,
		/// the function succeeds, and the last - error code is set to zero.
		/// </remarks>
		public:
		static
		readonly
		uint32
		Создать_Новый_Файл_И_Открыть_Его_Перезаписав_Его_Если_Он_Существует =
		2;




		/// <summary>
		/// Создать новый файл и открыть его только в том случае, если он не существует.
		/// 
		/// Если файл существует - открытие файла завершится неудачей.
		/// </summary>
		/// 
		/// <remarks>
		/// CREATE_NEW.
		/// 
		/// Creates a new file, only if it does not already exist.
		/// 
		/// If the specified file exists, the function fails
		/// and the last-error code is set to ERROR_FILE_EXISTS(80).
		/// 
		/// If the specified file does not exist and is a valid path to a writable location,
		/// a new file is created.
		/// </remarks>
		public:
		static
		readonly
		uint32
		Создать_Новый_Файл_И_Открыть_Его_Только_Если_Он_Не_Существует =
		1;




		/// <summary>
		/// Открыть файл если он существует или создать и открыть если он не существует
		/// </summary>
		/// 
		/// <remarks>
		/// OPEN_ALWAYS.
		/// 
		/// Opens a file, always.
		/// 
		/// If the specified file exists,
		/// the function succeeds and the last-error code is set to ERROR_ALREADY_EXISTS (183).
		/// 
		/// If the specified file does not exist and is a valid path to a writable location,
		/// the function creates a file and the last-error code is set to zero.
		/// </remarks>
		public:
		static
		readonly
		uint32
		Открыть_Файл_Если_Он_Существует_Или_Создать_И_Открыть_Если_Он_Не_Существует =
		4;




		/// <summary>
		/// Открыть файл только если он существует.
		/// 
		/// Если файл не существует - открытие файла завершится неудачей.
		/// </summary>
		/// 
		/// <remarks>
		/// OPEN_EXISTING.
		/// 
		/// Opens a file or device, only if it exists.
		/// 
		/// If the specified file or device does not exist,
		/// the function fails and the last-error code is set to ERROR_FILE_NOT_FOUND (2).
		/// </remarks>
		public:
		static
		readonly
		uint32
		Открыть_Файл_Только_Если_Он_Существует =
		3;




		/// <summary>
		/// Открыть файл и установить его длину в ноль только если он существует.
		/// 
		/// Если файл не существует - открытие файла завершится неудачей.
		/// </summary>
		/// 
		/// <remarks>
		/// TRUNCATE_EXISTING.
		/// 
		/// Opens a file and truncates it so that its size is zero bytes, only if it exists.
		/// 
		/// If the specified file does not exist,
		/// the function fails and the last-error code is set to ERROR_FILE_NOT_FOUND (2).
		/// 
		/// The calling process must open the file with the GENERIC_WRITE bit set
		/// as part of the dwDesiredAccess parameter.
		/// </remarks>
		public:
		static
		readonly
		uint32
		Открыть_Файл_И_Установить_Его_Длину_В_Ноль_Только_Если_Он_Существует =
		5;
	};




	/// <summary>
	/// Атрибуты файла
	/// </summary>
	public:
	class
	Атрибуты
	{
		/// <summary>
		/// Архивный файл
		/// </summary>
		/// 
		/// <remarks>
		/// FILE_ATTRIBUTE_ARCHIVE
		/// 
		/// 32 (0x20).
		/// 
		/// The file should be archived.
		/// Applications use this attribute to mark files for backup or removal.
		/// </remarks>
		public:
		static
		readonly
		uint32
		Архивный =
		0x20;




		/// <summary>
		/// Зашифрованный файл
		/// </summary>
		/// 
		/// <remarks>
		/// FILE_ATTRIBUTE_ENCRYPTED.
		/// 
		/// 16384 (0x4000).
		/// 
		/// The file or directory is encrypted.
		/// 
		/// For a file, this means that all data in the file is encrypted.
		/// For a directory, this means that encryption is the default for newly created files and subdirectories.
		/// For more information, see File Encryption.
		/// 
		/// This flag has no effect if FILE_ATTRIBUTE_SYSTEM is also specified.
		/// 
		/// This flag is not supported on Home, Home Premium, Starter, or ARM editions of Windows.
		/// </remarks>
		public:
		static
		readonly
		uint32
		Зашифрованный =
		0x4000;




		/// <summary>
		/// Скрытый файл
		/// </summary>
		/// 
		/// <remarks>
		/// FILE_ATTRIBUTE_HIDDEN.
		/// 
		/// 2 (0x2).
		/// 
		/// The file is hidden.
		/// Do not include it in an ordinary directory listing.
		/// </remarks>
		public:
		static
		readonly
		uint32
		Скрытый =
		0x2;




		/// <summary>
		/// Нормальный файл.
		/// 
		/// Свойство действительно только если указано только оно.
		/// </summary>
		/// 
		/// <remarks>
		/// FILE_ATTRIBUTE_NORMAL.
		/// 
		/// 128 (0x80).
		/// 
		/// The file does not have other attributes set.
		/// This attribute is valid only if used alone.
		/// </remarks>
		public:
		static
		readonly
		uint32
		Нормальный =
		0x80;




		/// <summary>
		/// Файл только для чтения
		/// </summary>
		/// 
		/// <remarks>
		/// FILE_ATTRIBUTE_READONLY.
		/// 
		/// 1 (0x1).
		/// 
		/// The file is read only.
		/// Applications can read the file, but cannot write to or delete it.
		/// </remarks>
		public:
		static
		readonly
		uint32
		Только_Чтение =
		0x1;




		/// <summary>
		/// Системный файл
		/// </summary>
		/// 
		/// <remarks>
		/// FILE_ATTRIBUTE_SYSTEM.
		/// 
		/// 4 (0x4).
		/// 
		/// The file is part of or used exclusively by an operating system.
		/// </remarks>
		public:
		static
		readonly
		uint32
		Системный =
		0x4;




		/// <summary>
		/// Временный файл
		/// </summary>
		/// 
		/// <remarks>
		/// FILE_ATTRIBUTE_TEMPORARY.
		/// 
		/// 256 (0x100).
		/// 
		/// The file is being used for temporary storage.
		/// For more information, see the Caching Behavior section of this topic.
		/// </remarks>
		public:
		static
		readonly
		uint32
		Временный =
		0x100;
	};




	/// <summary>
	/// Флаги файла
	/// </summary>
	public:
	class
	Флаги
	{
		/// <summary>
		/// Семантика бэкапа.
		/// 
		/// Необходимо указывать этот флаг при открытии папки.
		/// </summary>
		/// 
		/// <remarks>
		/// FILE_FLAG_BACKUP_SEMANTICS.
		/// 
		/// 0x02000000.
		/// 
		/// The file is being opened or created for a backup or restore operation.
		/// The system ensures that the calling process overrides file security checks
		/// when the process has SE_BACKUP_NAME and SE_RESTORE_NAME privileges.
		/// For more information, see Changing Privileges in a Token.
		/// 
		/// You must set this flag to obtain a handle to a directory.
		/// A directory handle can be passed to some functions instead of a file handle.
		/// For more information, see the Remarks section.
		/// </remarks>
		public:
		static
		readonly
		uint32
		Семантика_Бэкапа =
		0x02000000;




		/// <summary>
		/// Удалить файл при закрытии.
		/// 
		/// Для совместного доступа требуется указывать Удаление.
		/// </summary>
		/// 
		/// <remarks>
		/// FILE_FLAG_DELETE_ON_CLOSE.
		/// 
		/// 0x04000000.
		/// 
		/// The file is to be deleted immediately after all of its handles are closed,
		/// which includes the specified handle and any other open or duplicated handles.
		/// 
		/// If there are existing open handles to a file,
		/// the call fails unless they were all opened with the FILE_SHARE_DELETE share mode.
		/// 
		/// Subsequent open requests for the file fail, unless the FILE_SHARE_DELETE share mode is specified.
		/// </remarks>
		public:
		static
		readonly
		uint32
		Удалить_При_Закрытии =
		0x04000000;




		/// <summary>
		/// Без кэширования на уровне операционной системы
		/// </summary>
		/// 
		/// <remarks>
		/// FILE_FLAG_NO_BUFFERING.
		/// 
		/// 0x20000000.
		/// 
		/// The file or device is being opened with no system caching for data reads and writes.
		/// This flag does not affect hard disk caching or memory mapped files.
		/// 
		/// There are strict requirements for successfully working with files
		/// opened with CreateFile using the FILE_FLAG_NO_BUFFERING flag, for details see File Buffering.
		/// </remarks>
		public:
		static
		readonly
		uint32
		Без_Кэширования =
		0x20000000;




		/// <summary>
		/// Случайный доступ к файлу.
		/// 
		/// Может использоваться для оптимизации кэширования.
		/// </summary>
		/// 
		/// <remarks>
		/// FILE_FLAG_RANDOM_ACCESS.
		/// 
		/// 0x10000000.
		/// 
		/// Access is intended to be random. The system can use this as a hint to optimize file caching.
		/// This flag has no effect if the file system does not support cached I/O and FILE_FLAG_NO_BUFFERING.
		/// 
		/// For more information, see the Caching Behavior section of this topic.
		/// </remarks>
		public:
		static
		readonly
		uint32
		Случайный_Доступ =
		0x10000000;




		/// <summary>
		/// Файл будет читаться от начала до конца.
		/// 
		/// Может использоваться для оптимизации кэширования.
		/// </summary>
		/// 
		/// <remarks>
		/// FILE_FLAG_SEQUENTIAL_SCAN.
		/// 
		/// 0x08000000.
		/// 
		/// Access is intended to be sequential from beginning to end.
		/// The system can use this as a hint to optimize file caching.
		/// 
		/// This flag should not be used if read-behind (that is, reverse scans) will be used.
		/// 
		/// This flag has no effect if the file system does not support cached I/O and FILE_FLAG_NO_BUFFERING.
		/// 
		/// For more information, see the Caching Behavior section of this topic.
		/// </remarks>
		public:
		static
		readonly
		uint32
		Последовательное_Сканирование =
		0x08000000;




		/// <summary>
		/// Запись прямо на диск без кэширования
		/// </summary>
		/// 
		/// <remarks>
		/// FILE_FLAG_WRITE_THROUGH.
		/// 
		/// 0x80000000.
		/// 
		/// Write operations will not go through any intermediate cache, they will go directly to disk.
		/// 
		/// For additional information, see the Caching Behavior section of this topic.
		/// </remarks>
		public:
		static
		readonly
		uint32
		Запись_Прямо_На_Диск =
		0x80000000;
	};




	/// <summary>
	/// Недействительный описатель файла
	/// </summary>
	/// 
	/// <remarks>
	/// То же, что INVALID_HANDLE_VALUE
	/// </remarks>
	private:
	static
	generic *
	readonly
	Недействительный_Описатель;




	/// <summary>
	/// Описатель файла
	/// </summary>
	/// 
	/// <remarks>
	/// WinNT.h:
	/// 
	/// typedef PVOID HANDLE;
	/// </remarks>
	private:
	generic *
	Описатель =
	Недействительный_Описатель;




	private:
	static
	generic *
	operator new(readonly uint Длина_В_Байтах);




	private:
	static
	proc
	operator delete(generic * readonly Указатель);




	/// <summary>
	/// Пустой конструктор
	/// </summary>
	/// 
	/// <remarks>
	/// Не делает ничего, предназначен для внутреннего использования
	/// <remarks>
	private:
	Файл();




	/// <summary>
	/// Недействительный конструктор.
	/// 
	/// Выбрасывает Исключение Файла.
	/// </summary>
	private:
	Файл(readonly Файл &);




	/// <summary>
	/// Открывает файл.
	/// 
	/// В случае ошибки выбрасывает Исключение Файла.
	/// </summary>
	/// 
	/// <param name="Путь">Путь файла</param>
	/// <param name="Доступ">Требуемый доступ к файлу</param>
	/// <param name="Разделение_Доступа">Разделение доступа к файлу</param>
	/// <param name="Способ_Открытия">Способ открытия файла</param>
	/// <param name="Флаги_И_Атрибуты">Флаги и атрибуты файла</param>
	/// 
	/// <returns>
	/// Указатель на файл, который гарантированно не равен null
	/// </returns>
	public:
	static
	Файл *
	Открыть
	(
		readonly uni_16_le * readonly Путь,
		readonly uint32 Доступ,
		readonly uint32 Совместный_Доступ,
		readonly uint32 Способ_Открытия,
		readonly uint32 Флаги_И_Атрибуты
	);




	/// <summary>
	/// Открывает файл.
	/// 
	/// В случае ошибки выбрасывает Исключение Файла.
	/// </summary>
	/// 
	/// <param name="Путь">Путь файла</param>
	/// <param name="Доступ">Требуемый доступ к файлу</param>
	/// <param name="Разделение_Доступа">Разделение доступа к файлу</param>
	/// <param name="Способ_Открытия">Способ открытия файла</param>
	/// 
	/// <returns>
	/// Указатель на файл, который гарантированно не равен null
	/// </returns>
	public:
	static
	Файл *
	Открыть
	(
		readonly uni_16_le * readonly Путь,
		readonly uint32 Доступ,
		readonly uint32 Совместный_Доступ,
		readonly uint32 Способ_Открытия
	);




	/// <summary>
	/// Закрывает файл
	/// </summary>
	/// 
	/// <remarks>
	/// Закрывает описатель файла и освобождает экземпляр класса Файл
	/// </remarks>
	public:
	static
	proc
	Закрыть(::Файл * readonly Файл);




	/// <summary>
	/// Возвращает длину файла
	/// </summary>
	public:
	uint64
	Получить_Длину();




	/// <summary>
	/// Возвращает длину файла
	/// </summary>
	public:
	static
	uint64
	Получить_Длину(readonly uni_16_le * readonly Путь);




	/// <summary>
	/// Отсчёт смещения в файле
	/// </summary>
	/// 
	/// <remarks>
	/// Тип uint32:
	/// 
	/// DWORD dwMoveMethod - значения передаются в функции Windows API.
	/// <remarks>
	public:
	class
	Отсчёт_Смещения
	{
		/// <summary>
		/// Отсчёт смещения от начала файла
		/// </summary>
		/// 
		/// <remarks>
		/// WinBase.h:
		/// 
		/// #define FILE_BEGIN   0
		/// </remarks>
		public:
		static
		readonly
		uint32
		От_Начала =
		0;




		/// <summary>
		/// Отсчёт смещения от текущей позиции в файле
		/// </summary>
		/// 
		/// <remarks>
		/// WinBase.h:
		/// 
		/// #define FILE_CURRENT 1
		/// </remarks>
		public:
		static
		readonly
		uint32
		От_Текущей_Позиции =
		1;




		/// <summary>
		/// Отсчёт смещения от конца файла
		/// </summary>
		/// 
		/// <remarks>
		/// WinBase.h:
		/// 
		/// #define FILE_END     2
		/// </remarks>
		public:
		static
		readonly
		uint32
		От_Конца =
		2;
	};




	/// <summary>
	/// Устанавливает позицию в файле
	/// </summary>
	public:
	proc
	Установить_Позицию
	(
		readonly uint32 Отсчёт_Смещения,
		readonly int64 Смещение
	);




	/// <summary>
	/// Устанавливает длину файла
	/// </summary>
	public:
	proc
	Установить_Длину(readonly uint64 Длина);




	private:
	uint32
	Прочитать_Длина_Uint32
	(
		byte * readonly Буфер,
		readonly uint32 Длина
	);




	/// <summary>
	/// Читает указанное количество байт из файла в буфер.
	/// 
	/// В случае ошибки выбрасывает Исключение Файла.
	/// </summary>
	/// 
	/// <param name="Буфер">Указатель на буфер</param>
	/// <param name="Длина">Длина чтения в байтах</param>
	/// 
	/// <returns>
	/// Фактическое количество прочитанных байт,
	/// которое может быть меньше запрошенного
	/// </returns>
	public:
	uint
	Прочитать
	(
		byte * readonly Буфер,
		readonly uint Длина
	);




	private:
	proc
	Записать_Длина_Uint32
	(
		readonly byte * readonly Буфер,
		readonly uint32 Длина
	);




	/// <summary>
	/// Записывает в файл
	/// </summary>
	public:
	proc
	Записать
	(
		readonly byte * readonly Буфер,
		readonly uint Длина
	);




	/// <summary>
	/// Возвращает bool - существует ли файл
	/// </summary>
	public:
	static
	bool
	Существует_Ли_Файл(readonly uni_16_le * readonly Путь);




	/// <summary>
	/// Возвращает bool - существует ли папка
	/// </summary>
	public:
	static
	bool
	Существует_Ли_Папка(readonly uni_16_le * readonly Путь);




	/// <summary>
	/// Удаляет файл
	/// </summary>
	public:
	static
	proc
	Удалить_Файл(readonly uni_16_le * readonly Путь);




	/// <summary>
	/// Перемещает файл или папку вместе с содержимым
	/// </summary>
	public:
	static
	proc
	Переместить_Файл_Или_Папку_Вместе_С_Содержимым
	(
		readonly uni_16_le * readonly Существующий_Путь,
		readonly uni_16_le * readonly Новый_Путь
	);




	/// <summary>
	/// Создаёт папку, если она не существует
	/// </summary>
	public:
	static
	proc
	Создать_Папку_Если_Она_Не_Существует(readonly uni_16_le * readonly Путь);




	/// <summary>
	/// Устанавливает текущую папку
	/// </summary>
	public:
	static
	proc
	Установить_Текущую_Папку(readonly uni_16_le * readonly Путь);




	/// <summary>
	/// Информация о найденном файле
	/// </summary>
	public:
	class
	Информация_О_Найденном_Файле
	{
		/// <summary>
		/// Имя найденного файла
		/// </summary>
		public:
		readonly
		uni_16_le *
		Имя;




		/// <summary>
		/// Флаг, показывающий, что это папка
		/// </summary>
		public:
		bool
		Папка;
	};




	/// <summary>
	/// Обработчик найденного файла
	/// </summary>
	/// 
	/// <returns>
	/// true - если нужно продолжить поиск.
	/// false - если поиск нужно остановить.
	/// </returns>
	public:
	typedef
	bool
	(*Обработчик_Найденного_Файла)(readonly Файл::Информация_О_Найденном_Файле * readonly Информация_О_Найденном_Файле);




	/// <summary>
	/// Находит файлы, соответствующие фильтру, и вызывает для каждого из них обработчик
	/// </summary>
	/// 
	/// <param name="Фильтр">
	/// Фильтр.
	/// 
	/// Например: L"C:\\Folder\\*"
	/// </param>
	/// 
	/// <param name="Обработчик_Найденного_Файла">Обработчик найденного файла</param>
	public:
	static
	proc
	Найти
	(
		readonly uni_16_le * Фильтр,
		readonly Обработчик_Найденного_Файла Обработчик_Найденного_Файла
	);




	/*************************************************************************************************************************/
	/********************************************* Communication ports *******************************************************/
	/*************************************************************************************************************************/




	/// <summary>
	/// The DTR (data-terminal-ready) flow control
	/// </summary>
	/// 
	/// <remarks>
	/// WinBase.h:
	/// 
	/// #define DTR_CONTROL_DISABLE   0x00
	/// #define DTR_CONTROL_ENABLE    0x01
	/// #define DTR_CONTROL_HANDSHAKE 0x02
	/// </remarks>
	public:
	class
	Dtr_Control
	{
		/// <summary>
		/// Disables the DTR line when the device is opened and leaves it disabled
		/// </summary>
		/// 
		/// <remarks>
		/// 
		/// </remarks>
		public:
		static
		readonly
		uint32
		Disable =
		0x00;




		/// <summary>
		/// Enables the DTR line when the device is opened and leaves it on
		/// </summary>
		/// 
		/// <remarks>
		/// 
		/// </remarks>
		public:
		static
		readonly
		uint32
		Enable =
		0x01;




		/// <summary>
		/// Enables DTR handshaking.
		/// If handshaking is enabled, it is an error for the application to adjust
		/// the line by using the EscapeCommFunction function.
		/// </summary>
		/// 
		/// <remarks>
		/// 
		/// </remarks>
		public:
		static
		readonly
		uint32
		Handshake =
		0x02;
	};




	/// <summary>
	/// The RTS (request-to-send) flow control
	/// </summary>
	/// 
	/// <remarks>
	/// WinBase.h:
	/// 
	/// #define RTS_CONTROL_DISABLE    0x00
	/// #define RTS_CONTROL_ENABLE     0x01
	/// #define RTS_CONTROL_HANDSHAKE  0x02
	/// #define RTS_CONTROL_TOGGLE     0x03
	/// </remarks>
	public:
	class
	Rts_Control
	{
		/// <summary>
		/// Disables the RTS line when the device is opened and leaves it disabled
		/// </summary>
		/// 
		/// <remarks>
		/// 
		/// </remarks>
		public:
		static
		readonly
		uint32
		Disable =
		0x00;




		/// <summary>
		/// Enables the RTS line when the device is opened and leaves it on
		/// </summary>
		/// 
		/// <remarks>
		/// 
		/// </remarks>
		public:
		static
		readonly
		uint32
		Enable =
		0x01;




		/// <summary>
		/// Enables RTS handshaking. The driver raises the RTS line when the "type-ahead" (input) buffer
		/// is less than one-half full and lowers the RTS line when the buffer is more than three-quarters full.
		/// If handshaking is enabled, it is an error for the application to adjust the line by using the
		/// EscapeCommFunction function.
		/// </summary>
		/// 
		/// <remarks>
		/// 
		/// </remarks>
		public:
		static
		readonly
		uint32
		Handshake =
		0x02;




		/// <summary>
		/// Specifies that the RTS line will be high if bytes are available for transmission.
		/// After all buffered bytes have been sent, the RTS line will be low.
		/// </summary>
		/// 
		/// <remarks>
		/// 
		/// </remarks>
		public:
		static
		readonly
		uint32
		Toggle =
		0x03;
	};




	/// <summary>
	/// The parity scheme to be used
	/// </summary>
	/// 
	/// <remarks>
	/// WinBase.h:
	/// 
	/// #define NOPARITY    0
	/// #define ODDPARITY   1
	/// #define EVENPARITY  2
	/// #define MARKPARITY  3
	/// #define SPACEPARITY 4
	/// </remarks>
	public:
	class
	Parity
	{
		/// <summary>
		/// 
		/// </summary>
		/// 
		/// <remarks>
		/// 
		/// </remarks>
		public:
		static
		readonly
		uint8
		No =
		0;




		/// <summary>
		/// 
		/// </summary>
		/// 
		/// <remarks>
		/// 
		/// </remarks>
		public:
		static
		readonly
		uint8
		Odd =
		1;




		/// <summary>
		/// 
		/// </summary>
		/// 
		/// <remarks>
		/// 
		/// </remarks>
		public:
		static
		readonly
		uint8
		Even =
		2;




		/// <summary>
		/// 
		/// </summary>
		/// 
		/// <remarks>
		/// 
		/// </remarks>
		public:
		static
		readonly
		uint8
		Mark =
		3;




		/// <summary>
		/// 
		/// </summary>
		/// 
		/// <remarks>
		/// 
		/// </remarks>
		public:
		static
		readonly
		uint8
		Space =
		4;
	};




	/// <summary>
	/// The number of stop bits to be used
	/// </summary>
	/// 
	/// <remarks>
	/// WinBase.h:
	/// 
	/// #define ONESTOPBIT   0
	/// #define ONE5STOPBITS 1
	/// #define TWOSTOPBITS  2
	/// </remarks>
	public:
	class
	Stop_Bits
	{
		/// <summary>
		/// 
		/// </summary>
		/// 
		/// <remarks>
		/// 
		/// </remarks>
		public:
		static
		readonly
		uint8
		One =
		0;




		/// <summary>
		/// 
		/// </summary>
		/// 
		/// <remarks>
		/// 
		/// </remarks>
		public:
		static
		readonly
		uint8
		One_And_Half =
		1;




		/// <summary>
		/// 
		/// </summary>
		/// 
		/// <remarks>
		/// 
		/// </remarks>
		public:
		static
		readonly
		uint8
		Two =
		2;
	};




	public:
	class
	Comm_Control_Block
	{
		/* The baud rate at which the communications device operates.
		   This member can be an actual baud rate value, or one of the standard values: 110, 300, 600, 1200 etc.
		*/
		public:
		uint32
		baud_rate;




		/* If this member is "true", binary mode is enabled. Windows does not support non-binary mode transfers,
		   so this member must be "true".
		*/
		public:
		bool
		binary;




		/* If this member is "true", parity checking is performed and errors are reported */
		public:
		bool
		check_parity;




		/* If this member is "true", the CTS (clear-to-send) signal is monitored for output flow control.
		   If this member is "true" and CTS is turned off, output is suspended until CTS is sent again.
		*/
		public:
		bool
		outx_cts_flow;




		/* If this member is "true", the DSR (data-set-ready) signal is monitored for output flow control.
		   If this member is "true" and DSR is turned off, output is suspended until DSR is sent again.
		*/
		public:
		bool
		outx_dsr_flow;




		/* The DTR (data-terminal-ready) flow control */
		public:
		uint32
		Dtr_Control;




		/* If this member is "true", the communications driver is sensitive to the state of the DSR signal.
		   The driver ignores any bytes received, unless the DSR modem input line is high.
		*/
		public:
		bool
		dsr_sensitivity;




		/* If this member is "true", transmission continues after the input buffer has come within "x_off_limit"
		   bytes of being full and the driver has transmitted the "x_off_char" character to stop receiving bytes.
		   If this member is "false", transmission does not continue until the input buffer is within "x_on_limit"
		   bytes of being empty and the driver has transmitted the "x_on_char" character to resume reception.
		*/
		public:
		bool
		tx_continue_on_x_off;




		/* Indicates whether XON/XOFF flow control is used during transmission.
		   If this member is "true", transmission stops when the "x_off_char" character is received and starts
		   again when the "x_on_char" character is received.
		*/
		public:
		bool
		out_x;




		/* Indicates whether XON/XOFF flow control is used during reception.
		   If this member is "true", the "x_off_char" character is sent when the input buffer comes within
		   "x_off_limit" bytes of being full, and the "x_on_char" character is sent when the input buffer comes
		   within "x_on_limit" bytes of being empty.
		*/
		public:
		bool
		in_x;




		/* Indicates whether bytes received with parity errors are replaced with the character specified
		   by the "error_char" member. If this member is "true" and the fParity member is "true", replacement occurs.
		*/
		public:
		bool
		use_error_char;




		/* If this member is "true", null bytes are discarded when received */
		public:
		bool
		discard_null_bytes;




		/* The RTS (request-to-send) flow control */
		public:
		uint32
		Rts_Control;




		/* If this member is "true", the driver terminates all read and write operations with an error status
		   if an error occurs. The driver will not accept any further communications operations until the
		   application has acknowledged the error by calling the ClearCommError function.
		*/
		public:
		bool
		abort_on_error;




		/* The minimum number of bytes allowed in the input buffer before flow control is activated to
		   inhibit the sender. Note that the sender may transmit characters after the flow control signal
		   has been activated, so this value should never be zero. This assumes that either XON/XOFF, RTS,
		   or DTR input flow control is specified in "in_x", "rts_control", or "dtr_control".
		*/
		public:
		uint16
		x_on_limit;




		/* The maximum number of bytes allowed in the input buffer before flow control is activated to allow
		   transmission by the sender. This assumes that either XON/XOFF, RTS, or DTR input flow control is
		   specified in "in_x", "rts_control", or "dtr_control". The maximum number of bytes allowed is calculated
		   by subtracting this value from the size, in bytes, of the input buffer.
		*/
		public:
		uint16
		x_off_limit;




		/* The number of bits in the bytes transmitted and received: 4-8 bits */
		public:
		uint8
		byte_length;




		/* The parity scheme to be used */
		public:
		uint8
		Parity;




		/* The number of stop bits to be used */
		public:
		uint8
		Stop_Bits;




		/* The value of the XON character for both transmission and reception */
		public:
		char
		x_on_char;




		/* The value of the XOFF character for both transmission and reception */
		public:
		char
		x_off_char;




		/* The value of the character used to replace bytes received with a parity error */
		public:
		char
		error_char;




		/* The value of the character used to signal the end of data */
		public:
		char
		end_char;




		/* The value of the character used to signal an event */
		public:
		char
		event_char;
	};




	public:
	proc
	Comm_Set_State(readonly Comm_Control_Block * readonly Control_Block);




	public:
	proc
	Comm_Set_Timeouts
	(
		readonly uint32 read_interval,
		readonly uint32 read_total_multiplier,
		readonly uint32 read_total_readonlyant,
		readonly uint32 write_total_multiplier,
		readonly uint32 write_total_readonlyant
	);




	public:
	proc
	Comm_Setup_Buffers
	(
		readonly uint32 input,
		readonly uint32 output
	);




	/*	WinBase.h: #define PURGE_TXABORT 0x0001
				   #define PURGE_RXABORT 0x0002
				   #define PURGE_TXCLEAR 0x0004
				   #define PURGE_RXCLEAR 0x0008
	*/

	/* Terminates all outstanding overlapped write operations and returns immediately,
	   even if the write operations have not been completed.
	*/
	#define purge_tx_abort (0x0001)
	/* Terminates all outstanding overlapped read operations and returns immediately,
	   even if the read operations have not been completed.
	*/
	#define purge_rx_abort (0x0002)
	/* Clears the output buffer (if the device driver has one) */
	#define purge_tx_clear (0x0004)
	/* Clears the input buffer (if the device driver has one) */
	#define purge_rx_clear (0x0008)




	public:
	proc
	Comm_Purge(readonly uint32 flags);
};
