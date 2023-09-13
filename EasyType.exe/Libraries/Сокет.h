#pragma once




#include "Generic.h"
#include "Исключение.h"




/// <summary>
/// Сокет
/// </summary>
class
Сокет
{
	/// <summary>
	/// Исключение Сокета
	/// </summary>
	public:
	class
	Исключение : public ::Исключение
	{
		public:
		Исключение() : ::Исключение()
		{
			Имя_Типа = L"Сокет::Исключение";
		}
	};




	/// <summary>
	/// Исключение, выбрасываемое в случае закрытия соединения
	/// </summary>
	public:
	class
	Соединение_Закрыто : public Сокет::Исключение
	{
		public:
		Соединение_Закрыто() : Сокет::Исключение()
		{
			Имя_Типа = L"Сокет::Соединение_Закрыто";
		}
	};




	/// <summary>
	/// Исключение, выбрасываемое в случае таймаута приёма
	/// </summary>
	public:
	class
	Таймаут_Приёма : public Сокет::Исключение
	{
		public:
		Таймаут_Приёма() : Сокет::Исключение()
		{
			Имя_Типа = L"Сокет::Таймаут_Приёма";
		}
	};




	/// <summary>
	/// Семья Сокета
	/// </summary>
	public:
	class
	Семья
	{
		/// <summary>
		/// IPv4 - протокол Интернет, версия 4
		/// </summary>
		/// 
		/// <remarks>
		/// ws2def.h:
		/// 
		/// #define AF_INET 2
		/// </remarks>
		public:
		static
		readonly
		int32
		IPv4 = 2;




		/// <summary>
		/// IPv6 - протокол Интернет, версия 6
		/// </summary>
		/// 
		/// <remarks>
		/// ws2def.h:
		/// 
		/// #define AF_INET6 23
		/// </remarks>
		public:
		static
		readonly
		int32
		IPv6 = 23;
	};




	/// <summary>
	/// Тип Сокета
	/// </summary>
	public:
	class
	Тип
	{
		/// <summary>
		/// Потоковый тип Сокета
		/// </summary>
		/// 
		/// <remarks>
		/// WinSock2.h:
		/// 
		/// #define SOCK_STREAM 1
		/// </remarks>
		public:
		static
		readonly
		int32
		Поток = 1;




		/// <summary>
		/// Датаграммный тип Сокета
		/// </summary>
		/// 
		/// <remarks>
		/// WinSock2.h:
		/// 
		/// #define SOCK_DGRAM 2
		/// </remarks>
		public:
		static
		readonly
		int32
		Датаграмма = 2;
	};




	/// <summary>
	/// Протокол Сокета
	/// </summary>
	public:
	class
	Протокол
	{
		/// <summary>
		/// TCP
		/// </summary>
		/// 
		/// <remarks>
		/// ws2def.h:
		/// 
		/// enum IPPROTO::IPPROTO_TCP = 6
		/// </remarks>
		public:
		static
		readonly
		int32
		TCP = 6;




		/// <summary>
		/// TCP
		/// </summary>
		/// 
		/// <remarks>
		/// ws2def.h:
		/// 
		/// enum IPPROTO::IPPROTO_UDP = 17
		/// </remarks>
		public:
		static
		readonly
		int32
		UDP = 17;
	};




	/// <summary>
	/// Недействительный описатель Сокета
	/// </summary>
	/// 
	/// <remarks>
	/// То же, что INVALID_SOCKET
	/// </remarks>
	private: 
	static
	readonly
	uint
	Недействительный_Описатель =
	((uint)(sint)(-1));




	/// <summary>
	/// Описатель Сокета
	/// </summary>
	/// 
	/// <remarks>
	/// winsock2.h:
	/// 
	/// typedef UINT_PTR SOCKET;
	/// 
	/// 
	/// 
	/// 
	/// BaseTsd.h:
	/// 
	/// #if defined(_WIN64)
	///     typedef unsigned __int64 UINT_PTR;
	/// #else
	///     typedef unsigned int UINT_PTR;
	/// #endif
	/// 
	/// 
	/// 
	/// 
	/// A unsigned integer type for pointer precision.
	/// Use when casting a pointer to an integer to perform pointer arithmetic.
	/// 
	/// 
	/// 
	/// 
	/// Windows Sockets handles have no restrictions,
	/// other than that the value INVALID_SOCKET is not a valid socket.
	/// 
	/// Socket handles may take any value in the range 0 to INVALID_SOCKET–1.
	/// </remarks>
	private:
	uint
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
	Сокет();




	/// <summary>
	/// Недействительный конструктор.
	/// 
	/// Выбрасывает Исключение Сокета.
	/// </summary>
	private:
	Сокет(readonly Сокет &);




	/// <summary>
	/// Создаёт Сокет с указанной семьёй, типом и протоколом.
	/// 
	/// В случае ошибки выбрасывает Исключение Сокета.
	/// </summary>
	/// 
	/// <param name="Семья">Семья Сокета</param>
	/// <param name="Тип">Тип Сокета</param>
	/// <param name="Протокол">Протокол Сокета</param>
	/// 
	/// <returns>
	/// Указатель на Сокет, который гарантированно не равен null
	/// </returns>
	public:
	static
	Сокет *
	Создать
	(
		readonly int32 Семья,
		readonly int32 Тип,
		readonly int32 Протокол
	);




	/// <summary>
	/// Закрывает Сокет.
	/// 
	/// В случае ошибки выбрасывает Исключение Сокета.
	/// </summary>
	/// 
	/// <remarks>
	/// Закрывает Сокет и освобождает экземпляр класса Сокет
	/// </remarks>
	public:
	static
	proc
	Закрыть(::Сокет * readonly Сокет);




	/// <summary>
	/// Назначает Сокету локальный адрес IPv4 и порт
	/// </summary>
	/// 
	/// <param name="Адрес">Адрес IPv4, обычный порядок байтов</param>
	/// <param name="Порт">Порт, обычный порядок байтов</param>
	public:
	proc
	Назначить_Локальный_Адрес_И_Порт
	(
		readonly uint32 Адрес,
		readonly uint16 Порт
	);




	/// <summary>
	/// Помещает Сокет в состояние прослушивания входящих соединений
	/// </summary>
	public:
	proc
	Прослушивать_Входящие_Соединения
	(
		readonly uint32 Максимальная_Длина_Очереди_Входящих_Соединений
	);




	/// <summary>
	/// Принимает входящее соединение
	/// </summary>
	public:
	Сокет *
	Принять_Входящее_Соединение();




	/// <summary>
	/// Устанавливает соединение с указанным адресом IPv4 и портом
	/// </summary>
	/// 
	/// <param name="Адрес">Адрес IPv4, обычный порядок байтов</param>
	/// <param name="Порт">Порт, обычный порядок байтов</param>
	public:
	proc
	Установить_Соединение
	(
		readonly uint32 Адрес,
		readonly uint16 Порт
	);




	/// <summary>
	/// Завершает соединение
	/// </summary>
	public:
	proc
	Завершить_Соединение();




	/// <summary>
	/// Отправляет данные в соединённый Сокет
	/// </summary>
	/// 
	/// <param name="Буфер">Указатель на буфер с данными</param>
	/// <param name="Длина">Длина данных в байтах</param>
	public:
	proc
	Отправить
	(
		readonly byte * readonly Буфер,
		readonly uint Длина
	);




	/// <summary>
	/// Принимает данные из соединённого Сокета
	/// </summary>
	/// 
	/// <param name="Буфер">Буфер, в который записываются принимаемые данные</param>
	/// <param name="Длина">Длина буфера в байтах</param>
	/// 
	/// <returns>
	/// Количество принятых байт
	/// </returns>
	public:
	uint
	Принять
	(
		byte * readonly Буфер,
		readonly uint Длина
	);




	/// <summary>
	/// Отправляет указанному адресу IPv4 и порту датаграмму
	/// </summary>
	/// 
	/// <param name="Адрес">Адрес IPv4, обычный порядок байтов</param>
	/// <param name="Порт">Порт, обычный порядок байтов</param>
	/// <param name="Датаграмма">Указатель на буфер, содержащий датаграмму</param>
	/// 
	/// <param name="Длина">
	/// Длина датаграммы в байтах.
	/// Максимальная длина - 0x7FFFFFFF байт.
	/// </param>
	public:
	proc
	Отправить
	(
		readonly uint32 Адрес,
		readonly uint16 Порт,
		readonly byte * readonly Датаграмма,
		readonly uint Длина
	);




	/// <summary>
	/// Принимает датаграмму
	/// </summary>
	/// 
	/// <param name="Адрес">
	/// Указатель на uint32, в котором будет сохранён адрес IPv4, от которого пришла датаграмма.
	/// Обычный порядок байтов.
	/// Может быть равен null.
	/// </param>
	/// 
	/// <param name="Порт">
	/// Указатель на uint16, в котором будет сохранён порт, от которого пришла датаграмма.
	/// Обычный порядок байтов.
	/// Может быть равен null.
	/// </param>
	/// 
	/// <param name="Датаграмма">Указатель на буфер, принимающий датаграмму</param>
	/// 
	/// <param name="Длина">
	/// Длина буфера датаграммы в байтах.
	/// Максимальная длина - 0x7FFFFFFF байт.
	/// </param>
	/// 
	/// <returns>
	/// Длина полученной датаграммы
	/// </returns>
	public:
	uint
	Принять
	(
		uint32 * readonly Адрес,
		uint16 * readonly Порт,
		byte * readonly Датаграмма,
		readonly uint Длина
	);




	/// <summary>
	/// Получает локальный адрес IPv4 и порт
	/// </summary>
	/// 
	/// <param name="Адрес">
	/// Указатель на uint32, в котором будет сохранён локальный адрес IPv4.
	/// Обычный порядок байтов.
	/// Может быть равен null.
	/// </param>
	/// 
	/// <param name="Порт">
	/// Указатель на uint16, в котором будет сохранён локальный порт.
	/// Обычный порядок байтов.
	/// Может быть равен null.
	/// </param>
	public:
	proc
	Получить_Локальный_Адрес_И_Порт
	(
		uint32 * readonly Адрес,
		uint16 * readonly Порт
	);




	/// <summary>
	/// Получает удалённый адрес IPv4 и порт соединённого Сокета
	/// </summary>
	/// 
	/// <param name="Адрес">
	/// Указатель на uint32, в котором будет сохранён удалённый адрес IPv4.
	/// Обычный порядок байтов.
	/// Может быть равен null.
	/// </param>
	/// 
	/// <param name="Порт">
	/// Указатель на uint16, в котором будет сохранён удалённый порт.
	/// Обычный порядок байтов.
	/// Может быть равен null.
	/// </param>
	public:
	proc
	Получить_Удалённый_Адрес_И_Порт
	(
		uint32 * readonly Адрес,
		uint16 * readonly Порт
	);




	#if !defined(Бесконечность)
		/// <summary>
		/// WinBase.h:
		/// 
		/// #define INFINITE 0xFFFFFFFF
		/// </summary>
		#define Бесконечность (0xFFFFFFFF)
	#endif




	/// <summary>
	/// Устанавливает для Сокета таймаут приёма в миллисекундах
	/// </summary>
	/// 
	/// <param name="Миллисекунды">
	/// Таймаут в миллисекундах - должен быть больше нуля.
	/// Если Бесконечность - без таймаута.
	/// </param>
	public:
	proc
	Установить_Таймаут_Приёма(readonly uint32 Миллисекунды);
};
