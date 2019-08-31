// WindowsProject1.cpp : Определяет точку входа для приложения.
//

#include "framework.h"
#include "resource.h"
#include "WindowsProject1.h"

#include "..\common\generic.h"
#include "..\units\crt\crt.h"
#include "..\units\errors\errors.h"
#include "..\units\executable\executable.h"
#include "..\units\memory\memory.h"
#include "..\units\window.functions\window.functions.h"

#define MAX_LOADSTRING 100

// Глобальные переменные:
HINSTANCE hInst;                                // текущий экземпляр
WCHAR szTitle[MAX_LOADSTRING];                  // Текст строки заголовка
WCHAR szWindowClass[MAX_LOADSTRING];            // имя класса главного окна

// Отправить объявления функций, включенных в этот модуль кода:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPWSTR    lpCmdLine,
                     _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

	crt_initialize();
	errors_initialize();
	executable_initialize();

	//DialogBox(hInstance, MAKEINTRESOURCE(IDD_ABOUTBOX), null, About);
	//return 0;

    // Инициализация глобальных строк
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_WINDOWSPROJECT1, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    // Выполнить инициализацию приложения:
    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_WINDOWSPROJECT1));

    MSG msg;

    // Цикл основного сообщения:
    while (GetMessage(&msg, nullptr, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    return (int) msg.wParam;
}



//
//  ФУНКЦИЯ: MyRegisterClass()
//
//  ЦЕЛЬ: Регистрирует класс окна.
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc    = WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_WINDOWSPROJECT1));
    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_WINDOWSPROJECT1);
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

//
//   ФУНКЦИЯ: InitInstance(HINSTANCE, int)
//
//   ЦЕЛЬ: Сохраняет маркер экземпляра и создает главное окно
//
//   КОММЕНТАРИИ:
//
//        В этой функции маркер экземпляра сохраняется в глобальной переменной, а также
//        создается и выводится главное окно программы.
//

HWND EditControlHandle = null;

BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
   hInst = hInstance; // Сохранить маркер экземпляра в глобальной переменной

   HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
      CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, hInstance, nullptr);

   if (!hWnd)
   {
      return FALSE;
   }

   ShowWindow(hWnd, nCmdShow);
   UpdateWindow(hWnd);

   EditControlHandle = CreateWindow(L"EDIT", L"EDIT", WS_CHILD | ES_MULTILINE, 0, 0, 400, 400, hWnd, nullptr, hInstance, nullptr);
   if (!EditControlHandle) {
	   error_last();
	   error("!EditControlHandle");
	   return FALSE;
   }

   ShowWindow(EditControlHandle, nCmdShow);
   UpdateWindow(EditControlHandle);

   HFONT EditControlFont = CreateFontW(30, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Courier New");
   if (!EditControlFont) {
	   error_last();
	   error("InitInstance() - error in CreateFontW()");
	   return FALSE;
   }

   SendMessageW(EditControlHandle, WM_SETFONT, (WPARAM)EditControlFont, TRUE);

   return TRUE;
}

//static proc SetOurCaret() {
//	if (!EditControlHandle) {
//		error(L"EditControl ещё не создан");
//		return;
//	}
//
//	HDC hdc = GetDC(EditControlHandle);
//	if (!hdc) {
//		error_last();
//		error("SetOurCaret() - error in GetDC()");
//		return;
//	}
//
//	HFONT Font = (HFONT)SendMessageW(EditControlHandle, WM_GETFONT, 0, 0);
//	if (Font == null) {
//		error("Font == null");
//		return;
//	}
//
//	if (!SelectObject(hdc, Font)) {
//		error_last();
//		error("SetOurCaret() - error in SelectObject()");
//		return;
//	}
//
//	TEXTMETRICW TextMetricW;
//
//	if (!GetTextMetricsW(hdc, &TextMetricW)) {
//		error_last();
//		error("SetOurCaret() - error in GetTextMetricsW()");
//		return;
//	}
//
//	ReleaseDC(EditControlHandle, hdc);
//
//	//error_uint64("TextMetricW.tmHeight = ", TextMetricW.tmHeight);
//
//	//HANDLE Bitmap1 = LoadImageW(hInst, MAKEINTRESOURCE(IDB_BITMAP1), IMAGE_BITMAP, 0, 0, LR_SHARED);
//	//if (!Bitmap1) {
//	//	error_last();
//	//	error("!Bitmap1");
//	//	return;
//	//}
//
//	const uint32 BitmapWidth = 10;
//	const uint32 BitmapHeight = 50;
//
//	uint32 * BitmapBits = (uint32 *)memory_allocate_levelling(BitmapWidth * BitmapHeight * sizeof(uint32), 16);
//	if (!BitmapBits) {
//		error_last();
//		error("!BitmapBits");
//		return;
//	}
//
//	uint32 ColorValue = 0xFFFF00; // yellow
//
//	for (uint32 Index = 0; Index < BitmapWidth * BitmapHeight; Index++) {
//		BitmapBits[Index] = ColorValue;
//	}
//
//	/* Работает */
//	//const unsigned w = 0xFFFFFF, b = 0, y = 0xFFFF00; // colors: white, black, yellow
//	//unsigned bmp[] = {  // example 8x8 face image
//	//w,w,b,b,b,b,w,w,w,
//	//w,b,y,y,y,y,b,w,w,
//	//b,y,b,y,y,b,y,b,w,
//	//b,y,b,y,y,b,y,b,w,
//	//b,y,y,y,y,y,y,b,w,
//	//b,y,b,b,b,b,y,b,w,
//	//w,b,y,y,y,y,b,w,w,
//	//w,w,b,b,b,b,w,w,w };
//
//	//for (uint Index = 0; Index < 9 * 8; Index++) {
//	//	bmp[Index] = y;
//	//}
//
//	//HBITMAP Bitmap1 = CreateBitmap(9, 8, 32, 1, bmp);
//	//if (!Bitmap1) {
//	//	error_last();
//	//	error("!Bitmap1");
//	//	return;
//	//}
//
//	HBITMAP Bitmap1 = CreateBitmap(BitmapWidth, BitmapHeight, 32, 1, BitmapBits);
//	if (!Bitmap1) {
//		error_last();
//		error("!Bitmap1");
//		return;
//	}
//
//	memory_free(BitmapBits);
//
//	// Create a solid black caret. 
//	if (!CreateCaret(EditControlHandle, (HBITMAP)Bitmap1, 0, 0)) {
//		error_last();
//		error("!CreateCaret");
//		return;
//	}
//
//	//// Adjust the caret position, in client coordinates. 
//	//if (!SetCaretPos(2, 2)) {
//	//	error_last();
//	//	error("!SetCaretPos");
//	//	return;
//	//}
//
//	// Display the caret. 
//	if (!ShowCaret(EditControlHandle)) {
//		error_last();
//		error("!ShowCaret");
//		return;
//	}
//}

//
//  ФУНКЦИЯ: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  ЦЕЛЬ: Обрабатывает сообщения в главном окне.
//
//  WM_COMMAND  - обработать меню приложения
//  WM_PAINT    - Отрисовка главного окна
//  WM_DESTROY  - отправить сообщение о выходе и вернуться
//
//
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	//error_hexadecimal("message = ", message);

    switch (message)
    {
		//case WM_SETCURSOR:
		//case WM_SETFOCUS:

		//case WM_CHAR:
		//{
		//	error("WM_CHAR");

		//	SetOurCaret();
		//	return DefWindowProcW(hWnd, message, wParam, lParam);
		//}

		//case WM_KILLFOCUS:
		//{
		//	// The window is losing the keyboard focus, so destroy the caret. 
		//	DestroyCaret();
		//	break;
		//}

		//case WM_ACTIVATE:
		//{
		//	SendMessageW(EditControlHandle, WM_SETFOCUS, 0, 0);
		//	return DefWindowProc(hWnd, message, wParam, lParam);
		//}

		case WM_COMMAND:
		{
			WORD wParamHIWORD = HIWORD(wParam);
			WORD wParamLOWORD = LOWORD(wParam);

			// Menu
			if (wParamHIWORD == 0) {
				// Разобрать выбор в меню:
				switch (wParamLOWORD)
				{
					case IDM_ABOUT:
						DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
						break;
					case IDM_EXIT:
						DestroyWindow(hWnd);
						break;
					default:
						return DefWindowProc(hWnd, message, wParam, lParam);
				}
			}
			// Accelerator
			else if (wParamHIWORD == 1) {
				return DefWindowProc(hWnd, message, wParam, lParam);
			}
			// Control
			else {
				if (wParamHIWORD == EN_UPDATE) {
					//error("EN_UPDATE");

					//SetOurCaret();
				}
				else if (wParamHIWORD == EN_SETFOCUS) {
					//error("EN_SETFOCUS");

					//SetOurCaret();
				}

				return DefWindowProc(hWnd, message, wParam, lParam);
			}

			break;
		}

		case WM_PAINT:
			{
				PAINTSTRUCT ps;
				HDC hdc = BeginPaint(hWnd, &ps);
				// TODO: Добавьте сюда любой код прорисовки, использующий HDC...
				EndPaint(hWnd, &ps);
			}
			break;
		case WM_DESTROY:
			PostQuitMessage(0);
			break;
		default:
			return DefWindowProc(hWnd, message, wParam, lParam);
    }

    return 0;
}

// Обработчик сообщений для окна "О программе".
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);

    switch (message)
    {
		case WM_INITDIALOG:
		{
			return (INT_PTR)TRUE;
		}

		case WM_COMMAND:
			if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
			{
				EndDialog(hDlg, LOWORD(wParam));
				return (INT_PTR)TRUE;
			}
			break;
    }

    return (INT_PTR)FALSE;
}



