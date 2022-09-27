#include "framework.h"

#include "Keyboard.h"

#include "..\..\M.low.level\common\generic.h"
#include "..\..\M.low.level\units\errors\errors.h"
#include "..\..\M.low.level\units\memory\memory.h"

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

proc CaretSet(HWND WindowHandle) {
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
		if (KeyboardLayout == KeyboardLayouts.EnglishUS) {
			Color = 0xFFFF00;
		}
		else if (KeyboardLayout == KeyboardLayouts.RussianRU) {
			Color = 0xFF48F3;
		}
		else if (KeyboardLayout == KeyboardLayouts.UkrainianUA) {
			Color = 0x005F9F;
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

proc CaretRelease() {
	if (!Bitmap.Handle) return;

	if (!DeleteObject(Bitmap.Handle)) {
		error_last();
		error("CaretRelease() - error in DeleteObject(Bitmap.Handle)");
	}

	Bitmap.Handle = null;
}
