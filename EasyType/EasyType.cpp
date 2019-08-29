#include "framework.h"
#include "EasyType.h"

#include "..\units\errors\errors.h"
#include "..\units\crt\crt.h"
#include "..\units\executable\executable.h"
#include "..\units\window.functions\window.functions.h"

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
					 _In_opt_ HINSTANCE hPrevInstance,
					 _In_ LPWSTR	lpCmdLine,
					 _In_ int	   nCmdShow)
{
	UNREFERENCED_PARAMETER(hPrevInstance);
	UNREFERENCED_PARAMETER(lpCmdLine);

	crt_initialize();
	errors_initialize();
	if (!executable_initialize()) return false;
	windows_initialize();

	error(L"Тестируем. Число = ");

	return 0;
}
