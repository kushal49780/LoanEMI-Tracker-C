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

#define DATA_FILE "loans.txt"

typedef struct {
    char name[100];
    double principal;
    double rate;
    int months;
    double emi;
    double total;
} LoanRecord;

HWND hEditName, hEditPrincipal, hEditRate, hEditMonths, hEditSearch, hListView;

double CalculateEMI(double principal, double annualRate, int months) {
    if (months <= 0) return 0.0;
    if (annualRate <= 0.0) return principal / months;
    double monthlyRate = annualRate / (12.0 * 100.0);
    double factor = pow(1.0 + monthlyRate, months);
    return (principal * monthlyRate * factor) / (factor - 1.0);
}

void AddRowToListView(LoanRecord rec) {
    LVITEM lvi = {0};
    lvi.mask = LVIF_TEXT;
    lvi.iItem = ListView_GetItemCount(hListView);
    lvi.pszText = rec.name;
    int index = ListView_InsertItem(hListView, &lvi);

    char buf[64];
    sprintf(buf, "%.2f", rec.principal);
    ListView_SetItemText(hListView, index, 1, buf);

    sprintf(buf, "%.2f%%", rec.rate);
    ListView_SetItemText(hListView, index, 2, buf);

    sprintf(buf, "%d", rec.months);
    ListView_SetItemText(hListView, index, 3, buf);

    sprintf(buf, "%.2f", rec.emi);
    ListView_SetItemText(hListView, index, 4, buf);

    sprintf(buf, "%.2f", rec.total);
    ListView_SetItemText(hListView, index, 5, buf);
}

void LoadLoans(const char* filter) {
    ListView_DeleteAllItems(hListView);
    FILE* fp = fopen(DATA_FILE, "r");
    if (!fp) return;

    LoanRecord rec;
    char line[256];
    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%99[^|]|%lf|%lf|%d|%lf|%lf",
                   rec.name, &rec.principal, &rec.rate, &rec.months, &rec.emi, &rec.total) == 6) {
            if (!filter || strlen(filter) == 0 || strstr(rec.name, filter) != NULL) {
                AddRowToListView(rec);
            }
        }
    }
    fclose(fp);
}

void ClearInputs() {
    SetWindowText(hEditName, "");
    SetWindowText(hEditPrincipal, "");
    SetWindowText(hEditRate, "");
    SetWindowText(hEditMonths, "");
}

void AddLoanRecord(HWND hwnd) {
    char name[100], pStr[50], rStr[50], mStr[50];
    GetWindowText(hEditName, name, sizeof(name));
    GetWindowText(hEditPrincipal, pStr, sizeof(pStr));
    GetWindowText(hEditRate, rStr, sizeof(rStr));
    GetWindowText(hEditMonths, mStr, sizeof(mStr));

    if (strlen(name) == 0 || strlen(pStr) == 0 || strlen(rStr) == 0 || strlen(mStr) == 0) {
        MessageBox(hwnd, "Please fill in all loan fields before adding.", "Missing Input", MB_OK | MB_ICONWARNING);
        return;
    }

    double principal = atof(pStr);
    double rate = atof(rStr);
    int months = atoi(mStr);

    if (principal <= 0 || rate < 0 || months <= 0) {
        MessageBox(hwnd, "Please enter valid positive numbers for Principal, Rate, and Tenure.", "Invalid Value", MB_OK | MB_ICONERROR);
        return;
    }

    LoanRecord rec;
    strncpy(rec.name, name, sizeof(rec.name) - 1);
    rec.name[sizeof(rec.name) - 1] = '\0';
    rec.principal = principal;
    rec.rate = rate;
    rec.months = months;
    rec.emi = CalculateEMI(principal, rate, months);
    rec.total = rec.emi * months;

    FILE* fp = fopen(DATA_FILE, "a");
    if (fp) {
        fprintf(fp, "%s|%.2f|%.2f|%d|%.2f|%.2f\n",
                rec.name, rec.principal, rec.rate, rec.months, rec.emi, rec.total);
        fclose(fp);
    }

    AddRowToListView(rec);
    ClearInputs();
}

void DeleteSelectedRecord(HWND hwnd) {
    int sel = ListView_GetNextItem(hListView, -1, LVNI_SELECTED);
    if (sel == -1) {
        MessageBox(hwnd, "Select a loan row in the table first to delete.", "No Selection", MB_OK | MB_ICONINFORMATION);
        return;
    }

    ListView_DeleteItem(hListView, sel);

    int count = ListView_GetItemCount(hListView);
    FILE* fp = fopen(DATA_FILE, "w");
    if (fp) {
        char name[100], pStr[50], rStr[50], mStr[50], emiStr[50], totStr[50];
        for (int i = 0; i < count; i++) {
            ListView_GetItemText(hListView, i, 0, name, sizeof(name));
            ListView_GetItemText(hListView, i, 1, pStr, sizeof(pStr));
            ListView_GetItemText(hListView, i, 2, rStr, sizeof(rStr));
            ListView_GetItemText(hListView, i, 3, mStr, sizeof(mStr));
            ListView_GetItemText(hListView, i, 4, emiStr, sizeof(emiStr));
            ListView_GetItemText(hListView, i, 5, totStr, sizeof(totStr));
            fprintf(fp, "%s|%s|%.2f|%s|%s|%s\n", name, pStr, atof(rStr), mStr, emiStr, totStr);
        }
        fclose(fp);
    }
}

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
            LoadLoans("");
            break;
        }
        case WM_COMMAND: {
            switch (LOWORD(wParam)) {
                case ID_BTN_ADD:
                    AddLoanRecord(hwnd);
                    break;
                case ID_BTN_DELETE:
                    DeleteSelectedRecord(hwnd);
                    break;
                case ID_BTN_CLEAR:
                    ClearInputs();
                    break;
                case ID_BTN_SEARCH: {
                    char query[100];
                    GetWindowText(hEditSearch, query, sizeof(query));
                    LoadLoans(query);
                    break;
                }
                case ID_BTN_SHOWALL:
                    SetWindowText(hEditSearch, "");
                    LoadLoans("");
                    break;
            }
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
        DispatchMessage(&msg);DispatchMessage(&msg);
    }
    return (int)msg.wParam;
}
