#pragma once




#include "Generic.h"
#include "Исключение.h"




extern "C" proc error(const char * String);




proc error(const char * String_0, const char * String_1);

proc error(const char * String_0, const char * String_1, const char * String_2);




proc error(const wchar_t * String);

proc error(const wchar_t * String_0, const wchar_t * String_1);

proc error(const wchar_t * String_0, const wchar_t * String_1, const wchar_t * String_2);

proc error(const wchar_t * String_0, const wchar_t * String_1, const wchar_t * String_2, const wchar_t * String_3);

proc error(const wchar_t * String_0, const wchar_t * String_1, const wchar_t * String_2, const wchar_t * String_3, const wchar_t * String_4);

proc error(const wchar_t * String_0, const wchar_t * String_1, const wchar_t * String_2, const wchar_t * String_3, const wchar_t * String_4, const wchar_t * String_5);




proc error(const char * String, const uint64 Value);

proc error(const wchar_t * String, const uint64 Value);




proc error_hexadecimal(const char * String, const uint64 Value);

proc error_hexadecimal(const wchar_t * const String, const uint64 Value);




proc error_real64(const char * String, const real64 Value);

proc error_memory(const char * String, const byte * memory, const uint Length);




proc error_errno(readonly int Errno);

extern "C" proc error_errno();




proc error_last(readonly uint32 last_error);

proc error_last();




proc error_code(uint32 code);

extern "C" proc error_wsa();

proc error_common_dialog();




proc error_Исключение(readonly Исключение * readonly Исключение);
