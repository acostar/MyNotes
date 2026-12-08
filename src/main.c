#ifndef UNICODE
#define UNICODE
#define _UNICODE
#endif

#include <windows.h>
#include <commctrl.h>

// -------------------------------------------------------------------------
// CONTROL IDENTIFIERS
// -------------------------------------------------------------------------
#define ID_BTN_SAVE		101
#define ID_LISTVIEW_PROCESSES	1001
#define ID_STATIC_CONSOLE	1002

// -------------------------------------------------------------------------
// GLOBALS
// -------------------------------------------------------------------------
WNDPROC g_OldEditProc;
static COLORREF backgroundColor = RGB(42, 42, 42);
int g_editHeight = 40;
const wchar_t CLASS_NAME[] = L"DesktopApp";

// -------------------------------------------------------------------------
// VARIABLES
// -------------------------------------------------------------------------
HINSTANCE hInst;
HWND hMainWindow;
HWND hEditText;
HWND hButtonSave;
HWND hTitle;
HWND hText;
HWND hListView;

// -------------------------------------------------------------------------
// PROCEDURES
// -------------------------------------------------------------------------
LRESULT CALLBACK WindowProc(HWND hMainWindow, UINT message, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK EditSubclassProc(HWND hMainWindow, UINT message, WPARAM wParam, LPARAM lParam);

// -------------------------------------------------------------------------
// FUNCTIONS
// -------------------------------------------------------------------------

// -------------------------------------------------------------------------
// MAIN
// -------------------------------------------------------------------------
int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow) {
	(void)hPrevInstance; (void)pCmdLine;

	INITCOMMONCONTROLSEX icex = {0};
	icex.dwSize = sizeof(INITCOMMONCONTROLSEX);
	icex.dwICC = ICC_LISTVIEW_CLASSES;

	if (!InitCommonControlsEx(&icex)) return 0;

	WNDCLASSEX wc = {0};
	wc.cbSize = sizeof(WNDCLASSEX);
	wc.style = CS_HREDRAW | CS_VREDRAW;
	wc.lpfnWndProc = WindowProc;
	wc.hInstance = hInstance;
	wc.lpszClassName = CLASS_NAME;
	wc.hCursor = LoadCursor(NULL, IDC_ARROW);
	wc.hbrBackground = CreateSolidBrush(backgroundColor);
	if (!RegisterClassEx(&wc)) { MessageBox(NULL, L"Call to RegisterClassEx failed!", L"Fatal Error", MB_ICONERROR); return 1; }

	hInst = hInstance;
	
	hMainWindow = CreateWindowEx(
		WS_EX_OVERLAPPEDWINDOW,
		CLASS_NAME,
		L"My Notes App",
		WS_OVERLAPPEDWINDOW,
		CW_USEDEFAULT, CW_USEDEFAULT,
		CW_USEDEFAULT, CW_USEDEFAULT,
		NULL,
		NULL,
		hInstance,
		NULL
	);
	if (!hMainWindow) { MessageBox(NULL, L"Call to CreateWindowEx failed!", L"Fatal Error", MB_ICONERROR); return 1; }

	ShowWindow(hMainWindow, nCmdShow);
	UpdateWindow(hMainWindow);
	
	MSG msg = {0};
	while (GetMessage(&msg, NULL, 0, 0) > 0) {
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
	
	return (int) msg.wParam;
}

LRESULT CALLBACK WindowProc(HWND hMainWindow, UINT message, WPARAM wParam, LPARAM lParam) {
	switch (message) {
		case WM_CREATE: {
			RECT rect = {};
			GetClientRect(hMainWindow, &rect);

			long xRectSize = (rect.right - rect.left);
			long yRectSize = (rect.bottom - rect.top);

			// Static
			CreateWindowEx(0, L"STATIC", L"My Notes Ap", WS_CHILD | WS_VISIBLE | SS_LEFT,
		  		20, 20,
		  		440, 40,
		  		hMainWindow, NULL, hInst, NULL);
			
			CreateWindowEx(0, L"STATIC", NULL, WS_CHILD | WS_VISIBLE | SS_ETCHEDFRAME,
		  		rect.left + (xRectSize * 0.01), 70,
		 		xRectSize * 0.96, 1,
		  		hMainWindow, NULL, hInst, NULL);

			// Static
			hText = CreateWindowEx(0, L"STATIC", L"", WS_CHILD | WS_VISIBLE | SS_LEFT,
		  		20, 100,
		  		440, 40,
		  		hMainWindow, NULL, hInst, NULL);
			if (!hText) { return -1; }

			// Edit Text
			long xEditSize = xRectSize * 0.9; // 90% of the screen
			long yEditSize = yRectSize * 0.05; // 5% of the screen

			long xEditPosition = (rect.right - xEditSize) * 0.25;
			long yEditPosition = rect.bottom - yEditSize - ((rect.bottom - rect.top) * 0.01);

			hEditText = CreateWindowEx(WS_EX_OVERLAPPEDWINDOW, L"EDIT", L"", WS_CHILD | WS_VISIBLE | WS_TABSTOP | ES_AUTOHSCROLL | ES_LEFT,
			      xEditPosition, yEditPosition, // position (x, y)
			      xEditSize, g_editHeight, // size (x, y)
			      hMainWindow, NULL, hInst, NULL);
			if (!hEditText) { return - 1; }
			//SendMessageW(hEditText, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), TRUE);
			g_OldEditProc = (WNDPROC)SetWindowLongPtr(hEditText, GWLP_WNDPROC, (LONG_PTR)EditSubclassProc);
			SetFocus(hEditText);

			// Button
			long xBtnSize = xRectSize * 0.04; // 5% of the screen
			long yBtnSize = yRectSize * 0.04; // 5% of the screen

			long xBtnPosition = xEditPosition + xEditSize + (xRectSize * 0.005);
			long yBtnPosition = yEditPosition;
			hButtonSave = CreateWindowEx(WS_EX_OVERLAPPEDWINDOW, L"BUTTON", L"Save", WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
				xBtnPosition, yBtnPosition,
				xBtnSize, yBtnSize,
				hMainWindow, (HMENU)ID_BTN_SAVE, hInst, NULL);
			if (!hButtonSave) { return - 1; }

			// Edit Text
			hListView = CreateWindowExW(WS_EX_CLIENTEDGE, WC_LISTVIEW, L"",
			       WS_CHILD | WS_VISIBLE | WS_TABSTOP | LVS_OWNERDRAWFIXED | LVS_REPORT | LVS_NOCOLUMNHEADER | LVS_SINGLESEL | LVS_SHOWSELALWAYS,
			       200, 200, 600, 250, hMainWindow, NULL, hInst, NULL);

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
			HDC hdc = BeginPaint(hMainWindow, &ps);

			// Background
			SetDCBrushColor(hdc, RGB(32, 32,32));
			FillRect(hdc, &ps.rcPaint, (HBRUSH)GetStockObject(DC_BRUSH));
			EndPaint(hMainWindow, &ps);
			return 0;
		}
		case WM_COMMAND: {
			int wmId = LOWORD(wParam);
			int wmEvent = HIWORD(wParam);

			if (wmEvent == BN_CLICKED) {
				if (wmId == ID_BTN_SAVE) {
					SetWindowTextW(hEditText, L"");
				}
			}

			return 0;
		}
		case WM_SIZE: {
			RECT rect = {};
			GetClientRect(hMainWindow, &rect);

			long xRectSize = (rect.right - rect.left);
			long yRectSize = (rect.bottom - rect.top);

			// Edit Text
			long xEditSize = xRectSize * 0.9; // 90% of the screen
			long yEditSize = yRectSize * 0.05; // 5% of the screen

			long xEditPosition = (rect.right - xEditSize) * 0.25;
			long yEditPosition = rect.bottom - yEditSize - ((rect.bottom - rect.top) * 0.01);

			MoveWindow(hEditText, xEditPosition, yEditPosition, xEditSize, g_editHeight, 1);

			// Button
			long xBtnSize = xRectSize * 0.04; // 5% of the screen
			long yBtnSize = yRectSize * 0.04; // 5% of the screen

			long xBtnPosition = xEditPosition + xEditSize + (xRectSize * 0.005);
			long yBtnPosition = yEditPosition;

			MoveWindow(hButtonSave, xBtnPosition, yBtnPosition, xBtnSize, yBtnSize, 1);

			return 0;
		}
		case WM_DESTROY: PostQuitMessage(0); return 0;
	}

	return DefWindowProc(hMainWindow, message, wParam, lParam);
}

LRESULT CALLBACK EditSubclassProc(HWND hMainWindow, UINT message, WPARAM wParam, LPARAM lParam) {
	if (message == WM_KEYDOWN) {
		if (wParam == VK_RETURN) {
			int textLength = GetWindowTextLength(hEditText);
			wchar_t text[textLength + 1];

			GetWindowText(hEditText, text, textLength + 1);
			SetWindowText(hText, text);
			SetWindowTextW(hEditText, L"");
		}
	}

	return CallWindowProc(g_OldEditProc, hMainWindow, message, wParam, lParam);
}
