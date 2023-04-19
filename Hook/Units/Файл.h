#pragma once




#include ".\Generic.h"
#include ".\Исключение.h"




namespace Файл
{
	/// <summary>
	/// Исключение файла
	/// </summary>
	class Исключение_Файла : public Исключение
	{
		public: Исключение_Файла() : Исключение()
		{
			Имя_Типа = L"Исключение_Файла";
		}
	};




	/// <summary>
	/// Исключение, выбрасываемое в случае если файл не существует
	/// </summary>
	class Файл_Не_Существует : public Исключение_Файла
	{
		public: Файл_Не_Существует() : Исключение_Файла()
		{
			Имя_Типа = L"Файл_Не_Существует";

			Сообщение = L"Файл не существует";
		}
	};




	/// <summary>
	/// Описатель Файла
	/// </summary>
	/// 
	/// <remarks>
	/// WinNT.h:
	/// 
	/// typedef PVOID HANDLE;
	/// </remarks>
	typedef generic * Описатель_Файла;




	/// <summary>
	/// Доступ к файлу
	/// </summary>
	namespace Доступ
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
		readonly uint32 Чтение = 0x80000000;




		/// <summary>
		/// Доступ на запись в файл
		/// </summary>
		/// 
		/// <remarks>
		/// WinNT.h:
		/// 
		/// #define GENERIC_WRITE (0x40000000L)
		/// </remarks>
		readonly uint32 Запись = 0x40000000;




		/// <summary>
		/// Доступ на чтение и запись в файл
		/// </summary>
		readonly uint32 Чтение_И_Запись = Чтение | Запись;
	}




	/// <summary>
	/// Совместный доступ к файлу
	/// </summary>
	namespace Совместный_Доступ
	{
		/// <summary>
		/// Совместный доступ к файлу отсутствует
		/// </summary>
		readonly uint32 Отсутствует = 0x00000000;




		/// <summary>
		/// Совместный доступ на чтение файла
		/// </summary>
		/// 
		/// <remarks>
		/// WinNT.h:
		/// 
		/// #define FILE_SHARE_READ   0x00000001
		/// </remarks>
		readonly uint32 Чтение = 0x00000001;




		/// <summary>
		/// Совместный доступ на запись в файл
		/// </summary>
		/// 
		/// <remarks>
		/// WinNT.h:
		/// 
		/// #define FILE_SHARE_WRITE  0x00000002
		/// </remarks>
		readonly uint32 Запись = 0x00000002;




		/// <summary>
		/// Совместный доступ на удаление файла
		/// </summary>
		/// 
		/// <remarks>
		/// WinNT.h:
		/// 
		/// #define FILE_SHARE_DELETE 0x00000004
		/// </remarks>
		readonly uint32 Удаление = 0x00000004;
	}




	/// <summary>
	/// Открывает файл и возвращает его описатель.
	/// 
	/// В случае ошибки выбрасывает Исключение_Файла.
	/// </summary>
	/// 
	/// <param name="Путь">Путь файла</param>
	/// <param name="Доступ">Требуемый доступ к файлу</param>
	/// <param name="Разделение_Доступа">Разделение доступа к файлу</param>
	/// 
	/// <returns>
	/// Описатель файла, который гарантированно не равен null
	/// </returns>
	Описатель_Файла Открыть(readonly uni_16_le * readonly Путь, readonly uint32 Доступ, readonly uint32 Совместный_Доступ);




	uint64 Получить_Длину(readonly uni_16_le * readonly Путь);

	uint64 Получить_Длину(readonly Описатель_Файла Описатель_Файла);

	proc Установить_Длину(readonly Описатель_Файла Описатель_Файла, readonly uint64 Длина);




	/// <summary>
	/// Отсчёт смещения в файле
	/// </summary>
	/// 
	/// <remarks>
	/// Тип uint32:
	/// 
	/// DWORD dwMoveMethod - значения передаются в функции Windows API.
	/// <remarks>
	namespace Отсчёт_Смещения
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
		readonly uint32 От_Начала = 0;




		/// <summary>
		/// Отсчёт смещения от текущей позиции в файле
		/// </summary>
		/// 
		/// <remarks>
		/// WinBase.h:
		/// 
		/// #define FILE_CURRENT 1
		/// </remarks>
		readonly uint32 От_Текущей_Позиции = 1;




		/// <summary>
		/// Отсчёт смещения от конца файла
		/// </summary>
		/// 
		/// <remarks>
		/// WinBase.h:
		/// 
		/// #define FILE_END     2
		/// </remarks>
		readonly uint32 От_Конца = 2;
	}




	proc Установить_Позицию(readonly Описатель_Файла Описатель_Файла, readonly uint32 Отсчёт_Смещения, readonly int64 Смещение);




	/// <summary>
	/// Читает указанное количество байт из файла в буфер.
	/// 
	/// Возвращает фактическое количество прочитанных байт,
	/// которое может быть меньше запрошенного (например, в случае труб).
	/// 
	/// В случае ошибки выбрасывает Исключение_Файла.
	/// </summary>
	/// 
	/// <param name="Описатель_Файла">Описатель файла</param>
	/// <param name="Буфер">Указатель на буфер</param>
	/// <param name="Длина">Длина чтения в байтах</param>
	/// 
	/// <returns>
	/// Фактическое количество прочитанных байт,
	/// которое может быть меньше запрошенного (например, в случае труб).
	/// </returns>
	uint32 Прочитать(readonly Описатель_Файла Описатель_Файла, byte * readonly Буфер, readonly uint32 Длина);




	proc Записать(readonly Описатель_Файла Описатель_Файла, readonly byte * readonly Буфер, readonly uint32 Длина);




	proc Закрыть(readonly Описатель_Файла Описатель_Файла);




	bool Существует_Ли_Файл(readonly uni_16_le * readonly Путь);

	bool Существует_Ли_Папка(readonly uni_16_le * readonly Путь);




	proc Удалить_Файл(readonly uni_16_le * readonly Путь);




	proc Переместить_Файл_Или_Папку_Вместе_С_Содержимым(readonly uni_16_le * readonly Существующий_Путь, readonly uni_16_le * readonly Новый_Путь);




	proc Создать_Папку_Если_Она_Не_Существует(readonly uni_16_le * readonly Путь);

	proc Установить_Текущую_Папку(readonly uni_16_le * readonly Путь);




	typedef struct
	{
		uni_16_le * file_name;
		bool is_folder;
	} file_information_structure;

	typedef bool (*file_information_callback)(readonly file_information_structure * file_information);

	/* folder - with terminating slash, filter - "*" or another, callback is called for every matching file in the folder */
	bool files_find(readonly uni_16_le * folder, readonly uni_16_le * filter, readonly file_information_callback callback);




	/*************************************************************************************************************************/
	/********************************************* Communication ports *******************************************************/
	/*************************************************************************************************************************/




	/*	WinBase.h:	#define DTR_CONTROL_DISABLE   0x00
					#define DTR_CONTROL_ENABLE    0x01
					#define DTR_CONTROL_HANDSHAKE 0x02
	*/

	/* The DTR (data-terminal-ready) flow control */
	enum enum_dtr_control
	{
		/* Disables the DTR line when the device is opened and leaves it disabled */
		dtr_control_disable = 0x00,

		/* Enables the DTR line when the device is opened and leaves it on */
		dtr_control_enable = 0x01,

		/* Enables DTR handshaking.
		   If handshaking is enabled, it is an error for the application to adjust
		   the line by using the EscapeCommFunction function.
		*/
		dtr_control_handshake = 0x02
	};




	/*	WinBase.h:	#define RTS_CONTROL_DISABLE    0x00
					#define RTS_CONTROL_ENABLE     0x01
					#define RTS_CONTROL_HANDSHAKE  0x02
					#define RTS_CONTROL_TOGGLE     0x03
	*/

	/* The RTS (request-to-send) flow control */
	enum enum_rts_control
	{
		/* Disables the RTS line when the device is opened and leaves it disabled */
		rts_control_disable = 0x00,

		/* Enables the RTS line when the device is opened and leaves it on */
		rts_control_enable = 0x01,

		/* Enables RTS handshaking. The driver raises the RTS line when the "type-ahead" (input) buffer
		   is less than one-half full and lowers the RTS line when the buffer is more than three-quarters full.
		   If handshaking is enabled, it is an error for the application to adjust the line by using the
		   EscapeCommFunction function.
		*/
		rts_control_handshake = 0x02,

		/* Specifies that the RTS line will be high if bytes are available for transmission.
		   After all buffered bytes have been sent, the RTS line will be low.
		*/
		rts_control_toggle = 0x03
	};




	/*	WinBase.h:	#define NOPARITY    0
					#define ODDPARITY   1
					#define EVENPARITY  2
					#define MARKPARITY  3
					#define SPACEPARITY 4
	*/

	/* The parity scheme to be used */
	enum enum_parity
	{
		no_parity = 0,
		odd_parity = 1,
		even_parity = 2,
		mark_parity = 3,
		space_parity = 4
	};




	/*	WinBase.h:	#define ONESTOPBIT   0
					#define ONE5STOPBITS 1
					#define TWOSTOPBITS  2
	*/

	/* The number of stop bits to be used */
	enum enum_stop_bits
	{
		one_stop_bit = 0,
		one_and_half_stop_bits = 1,
		two_stop_bits = 2
	};




	typedef struct
	{
		/* The baud rate at which the communications device operates.
		   This member can be an actual baud rate value, or one of the standard values: 110, 300, 600, 1200 etc.
		*/
		uint32 baud_rate;

		/* If this member is "true", binary mode is enabled. Windows does not support non-binary mode transfers,
		   so this member must be "true".
		*/
		bool binary;

		/* If this member is "true", parity checking is performed and errors are reported */
		bool check_parity;

		/* If this member is "true", the CTS (clear-to-send) signal is monitored for output flow control.
		   If this member is "true" and CTS is turned off, output is suspended until CTS is sent again.
		*/
		bool outx_cts_flow;

		/* If this member is "true", the DSR (data-set-ready) signal is monitored for output flow control.
		   If this member is "true" and DSR is turned off, output is suspended until DSR is sent again.
		*/
		bool outx_dsr_flow;

		/* The DTR (data-terminal-ready) flow control */
		enum_dtr_control dtr_control;

		/* If this member is "true", the communications driver is sensitive to the state of the DSR signal.
		   The driver ignores any bytes received, unless the DSR modem input line is high.
		*/
		bool dsr_sensitivity;

		/* If this member is "true", transmission continues after the input buffer has come within "x_off_limit"
		   bytes of being full and the driver has transmitted the "x_off_char" character to stop receiving bytes.
		   If this member is "false", transmission does not continue until the input buffer is within "x_on_limit"
		   bytes of being empty and the driver has transmitted the "x_on_char" character to resume reception.
		*/
		bool tx_continue_on_x_off;

		/* Indicates whether XON/XOFF flow control is used during transmission.
		   If this member is "true", transmission stops when the "x_off_char" character is received and starts
		   again when the "x_on_char" character is received.
		*/
		bool out_x;

		/* Indicates whether XON/XOFF flow control is used during reception.
		   If this member is "true", the "x_off_char" character is sent when the input buffer comes within
		   "x_off_limit" bytes of being full, and the "x_on_char" character is sent when the input buffer comes
		   within "x_on_limit" bytes of being empty.
		*/
		bool in_x;

		/* Indicates whether bytes received with parity errors are replaced with the character specified
		   by the "error_char" member. If this member is "true" and the fParity member is "true", replacement occurs.
		*/
		bool use_error_char;

		/* If this member is "true", null bytes are discarded when received */
		bool discard_null_bytes;

		/* The RTS (request-to-send) flow control */
		enum_rts_control rts_control;

		/* If this member is "true", the driver terminates all read and write operations with an error status
		   if an error occurs. The driver will not accept any further communications operations until the
		   application has acknowledged the error by calling the ClearCommError function.
		*/
		bool abort_on_error;

		/* The minimum number of bytes allowed in the input buffer before flow control is activated to
		   inhibit the sender. Note that the sender may transmit characters after the flow control signal
		   has been activated, so this value should never be zero. This assumes that either XON/XOFF, RTS,
		   or DTR input flow control is specified in "in_x", "rts_control", or "dtr_control".
		*/
		uint16 x_on_limit;

		/* The maximum number of bytes allowed in the input buffer before flow control is activated to allow
		   transmission by the sender. This assumes that either XON/XOFF, RTS, or DTR input flow control is
		   specified in "in_x", "rts_control", or "dtr_control". The maximum number of bytes allowed is calculated
		   by subtracting this value from the size, in bytes, of the input buffer.
		*/
		uint16 x_off_limit;

		/* The number of bits in the bytes transmitted and received: 4-8 bits */
		uint8 byte_length;

		/* The parity scheme to be used */
		enum_parity parity;

		/* The number of stop bits to be used */
		enum_stop_bits stop_bits;

		/* The value of the XON character for both transmission and reception */
		char x_on_char;

		/* The value of the XOFF character for both transmission and reception */
		char x_off_char;

		/* The value of the character used to replace bytes received with a parity error */
		char error_char;

		/* The value of the character used to signal the end of data */
		char end_char;

		/* The value of the character used to signal an event */
		char event_char;
	} comm_control_block;




	bool comm_set_state(Описатель_Файла comm, readonly comm_control_block * control_block);

	bool comm_set_timeouts(Описатель_Файла comm, readonly uint32 read_interval, readonly uint32 read_total_multiplier, readonly uint32 read_total_readonlyant, readonly uint32 write_total_multiplier, readonly uint32 write_total_readonlyant);

	bool comm_setup_buffers(Описатель_Файла comm, readonly uint32 input, readonly uint32 output);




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




	bool comm_purge(Описатель_Файла comm, readonly uint32 flags);
}




namespace Журнал
{
	proc Запись_Оконного_Сообщения(readonly generic * readonly Описатель_Окна, readonly uint64 Message, readonly uint64 wParam, readonly uint64 lParam);
}
