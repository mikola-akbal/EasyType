#include "framework.h"

#include "KeyboardLayoutSwitcher.h"

#include "..\common\generic.h"
#include "..\units\errors\errors.h"
#include "..\units\memory\memory.h"

/* Здесь сделан один BITMAP на процесс - конфликты должны быть редкими
 * Если делать по-человечески, то нужно один на поток
*/
static struct {
	HBITMAP Handle = null;
	uint32 Width = 0;
	uint32 Height = 0;
	uint32 Color = 0;
} Bitmap;

static HBITMAP GetBitmap(uint32 Width, uint32 Height, uint32 Color) {
	if (Bitmap.Handle) {
		if (Bitmap.Width == Width && Bitmap.Height == Height && Bitmap.Color == Color) {
			return Bitmap.Handle;
		}

		if (!DeleteObject(Bitmap.Handle)) {
			error_last();
			error("GetBitmap() - error in DeleteObject(Bitmap.Handle)");
		}

		Bitmap.Handle = null;
	}

	uint32 * BitmapBits = null;

	do {
		BitmapBits = (uint32 *)memory_allocate_levelling(Width * Height * sizeof(uint32), 16);
		if (!BitmapBits) break;

		for (uint32 Index = 0; Index < Width * Height; Index++) {
			BitmapBits[Index] = Color;
		}

		Bitmap.Handle = CreateBitmap(Width, Height, 32, 1, BitmapBits);
		if (!Bitmap.Handle) {
			error_last();
			error("GetBitmap() - error in CreateBitmap()");
			break;
		}

		Bitmap.Width = Width;
		Bitmap.Height = Height;
		Bitmap.Color = Color;
	} while (0);

	memory_free(BitmapBits);

	return Bitmap.Handle;
}

static proc SetCaret(HWND WindowHandle) {
	if (!WindowHandle) return;

	HDC DeviceContext = null;

	do {
		DeviceContext = GetDC(WindowHandle);
		if (!DeviceContext) {
			error_last();
			error("SetCaret() - error in GetDC()");
			break;
		}

		HFONT Font = (HFONT)SendMessageW(WindowHandle, WM_GETFONT, 0, 0);
		if (Font == null) {
			Font = (HFONT)GetStockObject(SYSTEM_FONT);
			if (Font == null) {
				error("SetCaret() - error in GetStockObject(SYSTEM_FONT)");
				break;
			}
		}

		if (!SelectObject(DeviceContext, Font)) {
			error_last();
			error("SetCaret() - error in SelectObject(Font)");
			break;
		}

		TEXTMETRICW TextMetricW;

		if (!GetTextMetricsW(DeviceContext, &TextMetricW)) {
			error_last();
			error("SetCaret() - error in GetTextMetricsW()");
			break;
		}

		uint32 Height = TextMetricW.tmHeight;

		uint32 Width;
		if (Height <= 20) {
			Width = 2;
		}
		else if (Height <= 40) {
			Width = 3;
		}
		else if (Height <= 60) {
			Width = 4;
		}
		else {
			Width = 5;
		}

		/* Случаи ошибок в документации не указаны */
		DWORD ThreadId = GetWindowThreadProcessId(WindowHandle, null);

		/* Случаи ошибок в документации не указаны */
		HKL KeyboardLayout = GetKeyboardLayout(ThreadId);

		uint32 Color;
		if (KeyboardLayout == KeyboardLayoutEnglishUS) {
			Color = 0xFFD900;
		}
		else if (KeyboardLayout == KeyboardLayoutRussianRU) {
			Color = 0xFF5AEF;
		}
		else if (KeyboardLayout == KeyboardLayoutUkrainianUA) {
			Color = 0x0027FF;
		}
		else {
			Color = 0xFFFFFF;
		}

		HBITMAP Bitmap = GetBitmap(Width, Height, Color);
		if (!Bitmap) {
			error("SetCaret() - error in GetBitmap()");
			break;
		}

		if (!CreateCaret(WindowHandle, (HBITMAP)Bitmap, 0, 0)) {
			error_last();
			error("SetCaret() - error in CreateCaret()");
			break;
		}

		if (!ShowCaret(WindowHandle)) {
			error_last();
			error("SetCaret() - error in ShowCaret()");
			break;
		}
	} while (0);

	/* CloseHandle(Font) - выдаёт ошибку "The handle is invalid" */

	if (DeviceContext) {
		if (!ReleaseDC(WindowHandle, DeviceContext)) {
			error_last();
			error("SetCaret() - error in ReleaseDC()");
		}
	}
}

proc CaretColoringRelease() {
	if (!Bitmap.Handle) return;

	if (!DeleteObject(Bitmap.Handle)) {
		error_last();
		error("CaretColoringRelease() - error in DeleteObject(Bitmap.Handle)");
	}

	Bitmap.Handle = null;
}

extern "C"
__declspec(dllexport)
LRESULT
CALLBACK
CaretColoring(_In_ int code, _In_ WPARAM wParam, _In_ LPARAM lParam) {
	if (code < 0) {
		return CallNextHookEx(NULL, code, wParam, lParam);
	}

	if (code == HC_ACTION) {
		if (lParam) {
			CWPSTRUCT * Structure = (CWPSTRUCT *)lParam;

			switch (Structure->message) {
				case WM_COMMAND:
				{
					/* HIWORD(wParam):
					 * 0 - Menu
					 * 1 - Accelerator
					 * Control-defined notification code - Notification from child window
					*/
					switch (HIWORD(Structure->wParam)) {
						case EN_SETFOCUS:
						case EN_UPDATE:
						{
							/* lParam - Handle to the control window
							*/
							SetCaret((HWND)Structure->lParam);
							break;
						}
					}

					break;
				}
			}
		}
	}

	return CallNextHookEx(NULL, code, wParam, lParam);
}
