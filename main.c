#include <windows.h>
#include <commctrl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#pragma comment(lib, "comctl32.lib")

#define ID_EDIT_NAME 101
#define ID_EDIT_PRINCIPAL 102
#define ID_EDIT_RATE 103
#define ID_EDIT_MONTHS 104
#define ID_EDIT_SEARCH 105
#define ID_BTN_ADD 201
#define ID_BTN_SEARCH 202
#define ID_BTN_SHOWALL 203
#define ID_BTN_DELETE 204
#define ID_BTN_CLEAR 205
#define ID_LISTVIEW 301

HWND hEditName, hEditPrincipal, hEditRate, hEditMonths, hEditSearch, hListView;

void InitListViewColumns(HWND hList) {
    LVCOLUMN lvc = {0};
    lvc.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM;

    const char* headers[] = {"Borrower / Loan Name", "Principal (INR)", "Rate (%)", "Tenure (Mo)", "Monthly EMI (INR)", "Total Payable (INR)"};
    int widths[] = {170, 120, 80, 90, 140, 150};

    for (int i = 0; i < 6; i++) {
        lvc.iSubItem = i;
        lvc.pszText = (LPSTR)headers[i];
        lvc.cx = widths[i];
        ListView_InsertColumn(hList, i, &lvc);
    }
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE: {
            CreateWindow("STATIC", "Borrower / Loan Name:", WS_VISIBLE | WS_CHILD, 20, 20, 160, 20, hwnd, NULL, NULL, NULL);
            hEditName = CreateWindow("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL, 185, 18, 200, 24, hwnd, (HMENU)ID_EDIT_NAME, NULL, NULL);

            CreateWindow("STATIC", "Principal Amount (INR):", WS_VISIBLE | WS_CHILD, 410, 20, 160, 20, hwnd, NULL, NULL, NULL);
            hEditPrincipal = CreateWindow("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL, 575, 18, 180, 24, hwnd, (HMENU)ID_EDIT_PRINCIPAL, NULL, NULL);

            CreateWindow("STATIC", "Annual Interest Rate (%):", WS_VISIBLE | WS_CHILD, 20, 58, 160, 20, hwnd, NULL, NULL, NULL);
            hEditRate = CreateWindow("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL, 185, 56, 200, 24, hwnd, (HMENU)ID_EDIT_RATE, NULL, NULL);

            CreateWindow("STATIC", "Tenure (Months):", WS_VISIBLE | WS_CHILD, 410, 58, 160, 20, hwnd, NULL, NULL, NULL);
            hEditMonths = CreateWindow("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL, 575, 56, 180, 24, hwnd, (HMENU)ID_EDIT_MONTHS, NULL, NULL);

            CreateWindow("BUTTON", "Add & Calculate EMI", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON, 20, 98, 160, 30, hwnd, (HMENU)ID_BTN_ADD, NULL, NULL);
            CreateWindow("BUTTON", "Delete Selected", WS_VISIBLE | WS_CHILD, 195, 98, 130, 30, hwnd, (HMENU)ID_BTN_DELETE, NULL, NULL);
            CreateWindow("BUTTON", "Clear Fields", WS_VISIBLE | WS_CHILD, 340, 98, 110, 30, hwnd, (HMENU)ID_BTN_CLEAR, NULL, NULL);

            CreateWindow("STATIC", "Search Name:", WS_VISIBLE | WS_CHILD, 20, 145, 100, 20, hwnd, NULL, NULL, NULL);
            hEditSearch = CreateWindow("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL, 125, 142, 220, 24, hwnd, (HMENU)ID_EDIT_SEARCH, NULL, NULL);
            CreateWindow("BUTTON", "Search", WS_VISIBLE | WS_CHILD, 360, 140, 90, 28, hwnd, (HMENU)ID_BTN_SEARCH, NULL, NULL);
            CreateWindow("BUTTON", "Show All", WS_VISIBLE | WS_CHILD, 460, 140, 90, 28, hwnd, (HMENU)ID_BTN_SHOWALL, NULL, NULL);

            hListView = CreateWindow(WC_LISTVIEW, "", WS_VISIBLE | WS_CHILD | WS_BORDER | LVS_REPORT | LVS_SINGLESEL,
                                     20, 185, 760, 280, hwnd, (HMENU)ID_LISTVIEW, NULL, NULL);
            ListView_SetExtendedListViewStyle(hListView, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
            InitListViewColumns(hListView);
            break;
        }
        case WM_DESTROY:
            PostQuitMessage(0);
            break;
        default:
            return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    INITCOMMONCONTROLSEX icex = {sizeof(INITCOMMONCONTROLSEX), ICC_LISTVIEW_CLASSES};
    InitCommonControlsEx(&icex);

    WNDCLASS wc = {0};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = "LoanEMITrackerClass";
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);

    RegisterClass(&wc);

    HWND hwnd = CreateWindow("LoanEMITrackerClass", "Personal Loan & EMI Tracker (C & Win32 API)",
                             WS_OVERLAPPEDWINDOW & ~WS_MAXIMIZEBOX & ~WS_THICKFRAME,
                             CW_USEDEFAULT, CW_USEDEFAULT, 815, 520, NULL, NULL, hInstance, NULL);

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return (int)msg.wParam;
}
