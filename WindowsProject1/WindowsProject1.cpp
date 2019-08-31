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

static proc SetOurCaret() {
	if (!EditControlHandle) {
		error(L"EditControl ещё не создан");
		return;
	}

	HDC hdc = GetDC(EditControlHandle);
	if (!hdc) {
		error_last();
		error("SetOurCaret() - error in GetDC()");
		return;
	}

	HFONT Font = (HFONT)SendMessageW(EditControlHandle, WM_GETFONT, 0, 0);
	if (Font == null) {
		error("Font == null");
		return;
	}

	if (!SelectObject(hdc, Font)) {
		error_last();
		error("SetOurCaret() - error in SelectObject()");
		return;
	}

	TEXTMETRICW TextMetricW;

	if (!GetTextMetricsW(hdc, &TextMetricW)) {
		error_last();
		error("SetOurCaret() - error in GetTextMetricsW()");
		return;
	}

	ReleaseDC(EditControlHandle, hdc);

	//error_uint64("TextMetricW.tmHeight = ", TextMetricW.tmHeight);

	//HANDLE Bitmap1 = LoadImageW(hInst, MAKEINTRESOURCE(IDB_BITMAP1), IMAGE_BITMAP, 0, 0, LR_SHARED);
	//if (!Bitmap1) {
	//	error_last();
	//	error("!Bitmap1");
	//	return;
	//}

	const uint32 BitmapWidth = 10;
	const uint32 BitmapHeight = 50;

	uint32 * BitmapBits = (uint32 *)memory_allocate_levelling(BitmapWidth * BitmapHeight * sizeof(uint32), 16);
	if (!BitmapBits) {
		error_last();
		error("!BitmapBits");
		return;
	}

	uint32 ColorValue = 0xFFFF00; // yellow

	for (uint32 Index = 0; Index < BitmapWidth * BitmapHeight; Index++) {
		BitmapBits[Index] = ColorValue;
	}

	/* Работает */
	//const unsigned w = 0xFFFFFF, b = 0, y = 0xFFFF00; // colors: white, black, yellow
	//unsigned bmp[] = {  // example 8x8 face image
	//w,w,b,b,b,b,w,w,w,
	//w,b,y,y,y,y,b,w,w,
	//b,y,b,y,y,b,y,b,w,
	//b,y,b,y,y,b,y,b,w,
	//b,y,y,y,y,y,y,b,w,
	//b,y,b,b,b,b,y,b,w,
	//w,b,y,y,y,y,b,w,w,
	//w,w,b,b,b,b,w,w,w };

	//for (uint Index = 0; Index < 9 * 8; Index++) {
	//	bmp[Index] = y;
	//}

	//HBITMAP Bitmap1 = CreateBitmap(9, 8, 32, 1, bmp);
	//if (!Bitmap1) {
	//	error_last();
	//	error("!Bitmap1");
	//	return;
	//}

	HBITMAP Bitmap1 = CreateBitmap(BitmapWidth, BitmapHeight, 32, 1, BitmapBits);
	if (!Bitmap1) {
		error_last();
		error("!Bitmap1");
		return;
	}

	memory_free(BitmapBits);

	// Create a solid black caret. 
	if (!CreateCaret(EditControlHandle, (HBITMAP)Bitmap1, 0, 0)) {
		error_last();
		error("!CreateCaret");
		return;
	}

	//// Adjust the caret position, in client coordinates. 
	//if (!SetCaretPos(2, 2)) {
	//	error_last();
	//	error("!SetCaretPos");
	//	return;
	//}

	// Display the caret. 
	if (!ShowCaret(EditControlHandle)) {
		error_last();
		error("!ShowCaret");
		return;
	}
}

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

					SetOurCaret();
				}
				else if (wParamHIWORD == EN_SETFOCUS) {
					//error("EN_SETFOCUS");

					SetOurCaret();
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




/**************************************************************************************************/
/**************************************************************************************************/
/**************************************************************************************************/
/**************************************************************************************************/
/**************************************************************************************************/




//#define TEXTMATRIX(x, y) *(pTextMatrix + (y * nWindowCharsX) + x) 
//// Global variables.
//HINSTANCE hinst;                  // current instance 
//HBITMAP hCaret;                   // caret bitmap 
//HDC hdc;                          // device context  
//PAINTSTRUCT ps;                   // client area paint info 
//static char* pTextMatrix = NULL;  // points to text matrix 
//static int  nCharX,               // width of char. in logical units 
//nCharY,               // height of char. in logical units 
//nWindowX,             // width of client area 
//nWindowY,             // height of client area 
//nWindowCharsX,        // width of client area 
//nWindowCharsY,        // height of client area 
//nCaretPosX,           // x-position of caret 
//nCaretPosY;           // y-position of caret 
//static UINT uOldBlink;            // previous blink rate 
//int x, y;                         // coordinates for text matrix 
//TEXTMETRIC tm;                    // font information 
//
//LONG APIENTRY MainWndProc(
//	HWND hwnd,            // window handle 
//	UINT message,         // type of message 
//	UINT wParam,          // additional information 
//	LONG lParam)          // additional information 
//{
//
//	switch (message)
//	{
//	case WM_CREATE:
//		// Select a fixed-width system font, and get its text metrics.
//
//		hdc = GetDC(hwnd);
//		SelectObject(hdc,
//			GetStockObject(SYSTEM_FIXED_FONT));
//		GetTextMetrics(hdc, &tm);
//		ReleaseDC(hwnd, hdc);
//
//		// Save the avg. width and height of characters. 
//
//		nCharX = tm.tmAveCharWidth;
//		nCharY = tm.tmHeight;
//
//		return 0;
//
//	case WM_SIZE:
//		// Determine the width of the client area, in pixels 
//		// and in number of characters. 
//
//		nWindowX = LOWORD(lParam);
//		nWindowCharsX = max(1, nWindowX / nCharX);
//
//		// Determine the height of the client area, in 
//		// pixels and in number of characters. 
//
//		nWindowY = HIWORD(lParam);
//		nWindowCharsY = max(1, nWindowY / nCharY);
//
//		// Clear the buffer that holds the text input. 
//
//		if (pTextMatrix != NULL)
//			free(pTextMatrix);
//
//		// If there is enough memory, allocate space for the 
//		// text input buffer. 
//
//		pTextMatrix = (char *)malloc(nWindowCharsX * nWindowCharsY);
//
//		if (pTextMatrix == NULL) {
//			error("Not enough memory.");
//			return 0;
//		}
//		else
//			for (y = 0; y < nWindowCharsY; y++)
//				for (x = 0; x < nWindowCharsX; x++)
//					TEXTMATRIX(x, y) = ' ';
//
//		// Move the caret to the origin. 
//
//		SetCaretPos(0, 0);
//
//		return 0;
//
//	case WM_KEYDOWN:
//		switch (wParam)
//		{
//		case VK_HOME:       // Home 
//			nCaretPosX = 0;
//			break;
//
//		case VK_END:        // End 
//			nCaretPosX = nWindowCharsX - 1;
//			break;
//
//		case VK_PRIOR:      // Page Up 
//			nCaretPosY = 0;
//			break;
//
//		case VK_NEXT:       // Page Down 
//			nCaretPosY = nWindowCharsY - 1;
//			break;
//
//		case VK_LEFT:       // Left arrow 
//			nCaretPosX = max(nCaretPosX - 1, 0);
//			break;
//
//		case VK_RIGHT:      // Right arrow 
//			nCaretPosX = min(nCaretPosX + 1,
//				nWindowCharsX - 1);
//			break;
//
//		case VK_UP:         // Up arrow 
//			nCaretPosY = max(nCaretPosY - 1, 0);
//			break;
//
//		case VK_DOWN:       // Down arrow 
//			nCaretPosY = min(nCaretPosY + 1,
//				nWindowCharsY - 1);
//			break;
//
//		case VK_DELETE:     // Delete 
//
//		// Move all the characters that followed the 
//		// deleted character (on the same line) one 
//		// space back (to the left) in the matrix. 
//
//			for (x = nCaretPosX; x < nWindowCharsX; x++)
//				TEXTMATRIX(x, nCaretPosY) =
//				TEXTMATRIX(x + 1, nCaretPosY);
//
//			// Replace the last character on the 
//			// line with a space. 
//
//			TEXTMATRIX(nWindowCharsX - 1,
//				nCaretPosY) = ' ';
//
//			// The application will draw outside the 
//			// WM_PAINT message processing, so hide the caret. 
//
//			HideCaret(hwnd);
//
//			// Redraw the line, adjusted for the 
//			// deleted character. 
//
//			hdc = GetDC(hwnd);
//			SelectObject(hdc,
//				GetStockObject(SYSTEM_FIXED_FONT));
//
//			TextOutW(hdc, nCaretPosX * nCharX,
//				nCaretPosY * nCharY,
//				&TEXTMATRIX(nCaretPosX, nCaretPosY),
//				nWindowCharsX - nCaretPosX);
//
//			ReleaseDC(hwnd, hdc);
//
//			// Display the caret. 
//
//			ShowCaret(hwnd);
//
//			break;
//		}
//
//		// Adjust the caret position based on the 
//		// virtual-key processing. 
//
//		SetCaretPos(nCaretPosX * nCharX,
//			nCaretPosY * nCharY);
//
//		return 0;
//
//	case WM_CHAR:
//		switch (wParam)
//		{
//		case 0x08:          // Backspace 
//		// Move the caret back one space, and then 
//		// process this like the DEL key. 
//
//			if (nCaretPosX > 0)
//			{
//				nCaretPosX--;
//				SendMessage(hwnd, WM_KEYDOWN,
//					VK_DELETE, 1L);
//			}
//			break;
//
//		case 0x09:          // Tab 
//		// Tab stops exist every four spaces, so add 
//		// spaces until the user hits the next tab. 
//
//			do
//			{
//				SendMessage(hwnd, WM_CHAR, ' ', 1L);
//			} while (nCaretPosX % 4 != 0);
//			break;
//
//		case 0x0D:          // Carriage return 
//		// Go to the beginning of the next line. 
//		// The bottom line wraps around to the top. 
//
//			nCaretPosX = 0;
//
//			if (++nCaretPosY == nWindowCharsY)
//				nCaretPosY = 0;
//			break;
//
//		case 0x1B:        // Escape 
//		case 0x0A:        // Linefeed 
//			MessageBeep((UINT)-1);
//			break;
//
//		default:
//			// Add the character to the text buffer. 
//
//			TEXTMATRIX(nCaretPosX, nCaretPosY) =
//				(char)wParam;
//
//			// The application will draw outside the 
//			// WM_PAINT message processing, so hide the caret. 
//
//			HideCaret(hwnd);
//
//			// Draw the character on the screen. 
//
//			hdc = GetDC(hwnd);
//			SelectObject(hdc,
//				GetStockObject(SYSTEM_FIXED_FONT));
//
//			TextOut(hdc, nCaretPosX * nCharX,
//				nCaretPosY * nCharY,
//				&TEXTMATRIX(nCaretPosX, nCaretPosY), 1);
//
//			ReleaseDC(hwnd, hdc);
//
//			// Display the caret. 
//
//			ShowCaret(hwnd);
//
//			// Prepare to wrap around if you reached the 
//			// end of the line. 
//
//			if (++nCaretPosX == nWindowCharsX)
//			{
//				nCaretPosX = 0;
//				if (++nCaretPosY == nWindowCharsY)
//					nCaretPosY = 0;
//			}
//			break;
//		}
//
//		// Adjust the caret position based on the 
//		// character processing. 
//
//		SetCaretPos(nCaretPosX * nCharX,
//			nCaretPosY * nCharY);
//
//		return 0;
//
//	case WM_PAINT:
//		// Draw all the characters in the buffer, line by line. 
//
//		hdc = BeginPaint(hwnd, &ps);
//
//		SelectObject(hdc,
//			GetStockObject(SYSTEM_FIXED_FONT));
//
//		for (y = 0; y < nWindowCharsY; y++)
//			TextOut(hdc, 0, y * nCharY, &TEXTMATRIX(0, y),
//				nWindowCharsX);
//
//		EndPaint(hwnd, &ps);
//
//	case WM_SETFOCUS:
//		// The window has the input focus. Load the 
//		// application-defined caret resource. 
//
//		hCaret = LoadBitmap(hinst, MAKEINTRESOURCE(120));
//
//		// Create the caret. 
//
//		CreateCaret(hwnd, hCaret, 0, 0);
//
//		// Adjust the caret position. 
//
//		SetCaretPos(nCaretPosX * nCharX,
//			nCaretPosY * nCharY);
//
//		// Display the caret. 
//
//		ShowCaret(hwnd);
//
//		break;
//
//	case WM_KILLFOCUS:
//		// The window is losing the input focus, 
//		// so destroy the caret. 
//
//		DestroyCaret();
//
//		break;
//
//	default:
//		return DefWindowProc(hwnd, message, wParam, lParam);
//
//	}
//
//	return NULL;
//}
