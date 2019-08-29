#pragma once

#include "..\..\common\generic.h"

typedef struct {
	/* Полный путь */
	wchar_t * path;

	/* Папка, содержащая исполнимый файл, со слэшем на конце */
	wchar_t * folder;

	/* Имя файла */
	wchar_t * name;

	/* Расширение вместе с точкой */
	wchar_t * extension;

	/* Имя файла без расширения */
	wchar_t * name_without_extension;
} executable_structure;

extern executable_structure * executable;

bool executable_initialize();
proc executable_release();
