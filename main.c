#include <windows.h>
#include <dwmapi.h>
#include <tchar.h>

static DWORD MY_DWMWA_CAPTION_COLOR = 35;

static TCHAR szWindowClass[] = _T("DesktopApp");
static TCHAR szTitle[] = _T("MyNotes");

//static COLORREF textColor = RGB(255, 255, 255);
static COLORREF backgroundColor = RGB(42, 42, 42);

HINSTANCE hInst;

HWND hMainWindow;
HWND hEditText;
HWND hButtonSave;

LRESULT CALLBACK WindowsProcedure(_In_ HWND hMainWindow, _In_ UINT message, _In_ WPARAM wParam, _In_ LPARAM lParam) {
	switch (message) {
		case WM_CREATE: {
			hEditText = CreateWindowEx(WS_EX_OVERLAPPEDWINDOW, "EDIT", "", WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_MULTILINE | ES_AUTOVSCROLL | ES_WANTRETURN, 24, 24, 400, 240, hMainWindow, NULL, hInst, NULL);
			if (!hEditText) { return - 1; }
			SendMessageW(hEditText, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), TRUE);

			hButtonSave = CreateWindowEx(WS_EX_OVERLAPPEDWINDOW, "BUTTON", "Save", WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON, 425, 24, 50, 50, hMainWindow, NULL, hInst, NULL);
			if (!hButtonSave) { return - 1; }

			return 0;
		}
		case WM_CTLCOLOREDIT: {
			HDC editDC = (HDC)wParam;

			SetTextColor(editDC, RGB(240, 240, 240));
			SetBkColor(editDC, RGB(48, 48, 48));

			SetDCBrushColor(editDC, RGB(48, 48, 48));
			return (LRESULT)GetStockObject(DC_BRUSH);
		}
		case WM_PAINT: {
			PAINTSTRUCT ps;
			HDC paintDC = BeginPaint(hMainWindow, &ps);

			SetDCBrushColor(paintDC, RGB(32, 32,32));
			FillRect(paintDC, &ps.rcPaint, (HBRUSH)GetStockObject(DC_BRUSH));

			EndPaint(hMainWindow, &ps);
			return 0;
		}
		case WM_DESTROY: PostQuitMessage(0); break;
		default: return DefWindowProc(hMainWindow, message, wParam, lParam); break;
	}

	return 0;
}

int WINAPI WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPSTR lpCmdLine, _In_ int nCmdShow) {
	(void)hPrevInstance;
	(void)lpCmdLine;

	WNDCLASSEX wcex;

	wcex.cbSize = sizeof(WNDCLASSEX);
	wcex.style = CS_HREDRAW | CS_VREDRAW;
	wcex.lpfnWndProc = WindowsProcedure;
	wcex.cbClsExtra = 0;
	wcex.cbWndExtra = 0;
	wcex.hInstance = hInstance;
	wcex.hIcon = LoadIcon(wcex.hInstance, IDI_APPLICATION);
	wcex.hCursor = LoadCursor(NULL, IDC_ARROW);
	wcex.hbrBackground = CreateSolidBrush(backgroundColor);
	wcex.lpszMenuName = NULL;
	wcex.lpszClassName = szWindowClass;
	wcex.hIconSm = LoadIcon(wcex.hInstance, IDI_APPLICATION);

	if (!RegisterClassEx(&wcex)) {
		MessageBox(NULL, _T("Call to RegisterClassEx failed!"), _T("Windows Desktop Guided Tour."), MB_OK | MB_ICONERROR);
		return 1;
	}

	hInst = hInstance;
	
	hMainWindow = CreateWindowEx(WS_EX_OVERLAPPEDWINDOW, szWindowClass, szTitle, WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, NULL, NULL, hInstance, NULL);
	if (!hMainWindow) {
		MessageBox(NULL, _T("Call to CreateWindowEx failed!"), _T("Windows Desktop Guided Tour"), MB_OK | MB_ICONERROR);
		return 1;
	}

	DwmSetWindowAttribute(hMainWindow, MY_DWMWA_CAPTION_COLOR, &backgroundColor, sizeof(backgroundColor));

	ShowWindow(hMainWindow, nCmdShow);
	UpdateWindow(hMainWindow);
	
	MSG msg;
	while (GetMessage(&msg, NULL, 0, 0)) {
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
	
	return (int) msg.wParam;
}
