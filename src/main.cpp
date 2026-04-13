#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif

#include <windows.h>
#include <commctrl.h>
#include <string>
#include <windowsx.h>
#include "resource.h"
#include "converter.h"

#pragma comment(lib, "comctl32.lib")
#pragma comment(lib, "uxtheme.lib")

// ============================================================
// Color scheme
// ============================================================
#define CLR_BG_MAIN        RGB(234, 240, 246)   // light blue-gray background
#define CLR_HEADER_BG      RGB(30, 60, 114)     // dark navy header
#define CLR_HEADER_BG2     RGB(42, 82, 152)     // header gradient end
#define CLR_HEADER_TEXT    RGB(255, 255, 255)    // white header text
#define CLR_SUBTITLE       RGB(180, 200, 230)   // light subtitle
#define CLR_PANEL_BG       RGB(255, 255, 255)   // white panels
#define CLR_LABEL_TEXT     RGB(30, 60, 114)      // navy labels
#define CLR_EDIT_BG        RGB(248, 250, 253)    // very light blue edit bg
#define CLR_EDIT_BORDER    RGB(180, 195, 220)    // edit border
#define CLR_BTN_CONVERT    RGB(34, 139, 87)      // green convert button
#define CLR_BTN_CONVERT_HV RGB(28, 120, 75)      // green hover
#define CLR_BTN_SWAP       RGB(59, 130, 246)     // blue swap
#define CLR_BTN_SWAP_HV    RGB(45, 110, 220)     // blue hover
#define CLR_BTN_COPY       RGB(124, 58, 237)     // purple copy
#define CLR_BTN_COPY_HV    RGB(105, 45, 210)     // purple hover
#define CLR_BTN_CLEAR      RGB(220, 53, 69)      // red clear
#define CLR_BTN_CLEAR_HV   RGB(190, 40, 55)      // red hover
#define CLR_BTN_TEXT       RGB(255, 255, 255)     // white button text
#define CLR_RADIO_BG       CLR_BG_MAIN
#define CLR_HINT_TEXT      RGB(100, 116, 139)     // gray hint text

// ============================================================
// Layout constants
// ============================================================
#define WIN_W  720
#define WIN_H  640
#define HEADER_H  70
#define MARGIN  20
#define EDIT_H  160
#define BTN_H   34
#define BTN_W   100
#define LABEL_H  18
#define RADIO_W  140
#define RADIO_H  20
#define GAP     12

// ============================================================
// Globals
// ============================================================
static HINSTANCE g_hInst;
static HWND g_hWnd;
static HWND g_hInputEdit, g_hOutputEdit;
static HWND g_hRadioUni2Bij, g_hRadioBij2Uni;
static HWND g_hBtnConvert, g_hBtnSwap, g_hBtnCopy, g_hBtnClear;
static HWND g_hLabelInput, g_hLabelOutput, g_hLabelHint;

static HFONT g_hFontUnicode = nullptr;
static HFONT g_hFontBijoy = nullptr;
static HFONT g_hFontUI = nullptr;
static HFONT g_hFontUIBold = nullptr;
static HFONT g_hFontHeader = nullptr;
static HFONT g_hFontSubtitle = nullptr;
static HFONT g_hFontBtn = nullptr;

static HBRUSH g_hBrushBg = nullptr;
static HBRUSH g_hBrushPanel = nullptr;
static HBRUSH g_hBrushEditBg = nullptr;

static bool g_bijoyFontLoaded = false;
static wchar_t g_fontPath[MAX_PATH] = {};
static wchar_t g_fontPath2[MAX_PATH] = {};  // second font file

// Track hovered button
static HWND g_hoveredBtn = nullptr;

// ============================================================
// Font loading
// ============================================================
static std::wstring GetExeDir() {
    wchar_t path[MAX_PATH];
    GetModuleFileNameW(nullptr, path, MAX_PATH);
    std::wstring dir(path);
    size_t pos = dir.find_last_of(L"\\/");
    if (pos != std::wstring::npos) dir = dir.substr(0, pos);
    return dir;
}

static void LoadBijoyFont() {
    std::wstring exeDir = GetExeDir();

    // Load ALL SutonnyMJ font files for full coverage
    // Try multiple possible locations relative to EXE
    std::wstring fontNames[] = { L"SutonnyMJ Regular.ttf", L"SutonnyMJ.ttf" };
    std::wstring searchPaths[] = {
        exeDir + L"\\",
        exeDir + L"\\font\\Bijoy Font\\",
        exeDir + L"\\..\\font\\Bijoy Font\\",
        exeDir + L"\\..\\..\\font\\Bijoy Font\\",
        L"C:\\Windows\\Fonts\\"
    };

    int loaded = 0;
    for (const auto& path : searchPaths) {
        for (const auto& name : fontNames) {
            std::wstring full = path + name;
            if (GetFileAttributesW(full.c_str()) != INVALID_FILE_ATTRIBUTES) {
                int r = AddFontResourceExW(full.c_str(), FR_PRIVATE, nullptr);
                if (r > 0) {
                    if (loaded == 0) wcscpy_s(g_fontPath, full.c_str());
                    else if (loaded == 1) wcscpy_s(g_fontPath2, full.c_str());
                    loaded++;
                }
            }
        }
        if (loaded >= 2) break;
    }
    g_bijoyFontLoaded = (loaded > 0);

    if (!g_bijoyFontLoaded) {
        MessageBoxW(nullptr, 
            L"SutonnyMJ font not found! Bijoy preview will not work correctly.\n"
            L"Please ensure the 'font' folder is in the same directory as the application.",
            L"Font Warning", MB_OK | MB_ICONWARNING);
    }
}

static void UnloadBijoyFont() {
    if (g_bijoyFontLoaded) {
        if (g_fontPath[0]) RemoveFontResourceExW(g_fontPath, FR_PRIVATE, nullptr);
        if (g_fontPath2[0]) RemoveFontResourceExW(g_fontPath2, FR_PRIVATE, nullptr);
        g_bijoyFontLoaded = false;
    }
}

// ============================================================
// Helpers
// ============================================================
static std::wstring GetEditText(HWND hEdit) {
    int len = GetWindowTextLengthW(hEdit);
    if (len == 0) return L"";
    std::wstring text(len + 1, L'\0');
    GetWindowTextW(hEdit, &text[0], len + 1);
    text.resize(len);
    return text;
}

static void CopyToClipboard(HWND hWnd, const std::wstring& text) {
    if (text.empty()) return;
    if (!OpenClipboard(hWnd)) return;
    EmptyClipboard();
    size_t bytes = (text.size() + 1) * sizeof(wchar_t);
    HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (hMem) {
        wchar_t* p = static_cast<wchar_t*>(GlobalLock(hMem));
        if (p) { memcpy(p, text.c_str(), bytes); GlobalUnlock(hMem); SetClipboardData(CF_UNICODETEXT, hMem); }
    }
    CloseClipboard();
}

static bool IsUni2Bij() {
    return SendMessageW(g_hRadioUni2Bij, BM_GETCHECK, 0, 0) == BST_CHECKED;
}

static void UpdateFonts() {
    bool u2b = IsUni2Bij();
    HFONT inputFont = u2b ? g_hFontUnicode : (g_hFontBijoy ? g_hFontBijoy : g_hFontUnicode);
    HFONT outputFont = u2b ? (g_hFontBijoy ? g_hFontBijoy : g_hFontUnicode) : g_hFontUnicode;
    SendMessageW(g_hInputEdit, WM_SETFONT, (WPARAM)inputFont, TRUE);
    SendMessageW(g_hOutputEdit, WM_SETFONT, (WPARAM)outputFont, TRUE);

    SetWindowTextW(g_hLabelInput, u2b ? L"Input (Unicode):" : L"Input (Bijoy - SutonnyMJ):");
    SetWindowTextW(g_hLabelOutput, u2b ? L"Output (Bijoy - SutonnyMJ):" : L"Output (Unicode):");
}

// ============================================================
// Custom button drawing
// ============================================================
struct BtnColor { COLORREF normal; COLORREF hover; };

static BtnColor GetBtnColor(HWND hBtn) {
    if (hBtn == g_hBtnConvert) return { CLR_BTN_CONVERT, CLR_BTN_CONVERT_HV };
    if (hBtn == g_hBtnSwap)    return { CLR_BTN_SWAP, CLR_BTN_SWAP_HV };
    if (hBtn == g_hBtnCopy)    return { CLR_BTN_COPY, CLR_BTN_COPY_HV };
    if (hBtn == g_hBtnClear)   return { CLR_BTN_CLEAR, CLR_BTN_CLEAR_HV };
    return { RGB(100,100,100), RGB(80,80,80) };
}

static void DrawRoundRect(HDC hdc, RECT rc, int radius, COLORREF fill) {
    HBRUSH hBr = CreateSolidBrush(fill);
    HPEN hPen = CreatePen(PS_SOLID, 1, fill);
    HBRUSH oldBr = (HBRUSH)SelectObject(hdc, hBr);
    HPEN oldPen = (HPEN)SelectObject(hdc, hPen);
    RoundRect(hdc, rc.left, rc.top, rc.right, rc.bottom, radius, radius);
    SelectObject(hdc, oldBr);
    SelectObject(hdc, oldPen);
    DeleteObject(hBr);
    DeleteObject(hPen);
}

static void DrawButton(LPDRAWITEMSTRUCT dis) {
    HDC hdc = dis->hDC;
    RECT rc = dis->rcItem;
    HWND hBtn = dis->hwndItem;

    BtnColor clr = GetBtnColor(hBtn);
    bool hovered = (hBtn == g_hoveredBtn);
    bool pressed = (dis->itemState & ODS_SELECTED);

    COLORREF bg = pressed ? clr.hover : (hovered ? clr.hover : clr.normal);

    // Draw rounded button
    DrawRoundRect(hdc, rc, 8, bg);

    // Draw text
    wchar_t text[64];
    GetWindowTextW(hBtn, text, 64);
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, CLR_BTN_TEXT);
    SelectObject(hdc, g_hFontBtn);
    DrawTextW(hdc, text, -1, &rc, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

    // Focus rect
    if (dis->itemState & ODS_FOCUS) {
        RECT frc = rc;
        InflateRect(&frc, -3, -3);
        DrawFocusRect(hdc, &frc);
    }
}

// ============================================================
// Draw header with gradient
// ============================================================
static void DrawHeader(HDC hdc, int width) {
    for (int y = 0; y < HEADER_H; y++) {
        float t = (float)y / HEADER_H;
        int r = (int)(GetRValue(CLR_HEADER_BG) * (1 - t) + GetRValue(CLR_HEADER_BG2) * t);
        int g = (int)(GetGValue(CLR_HEADER_BG) * (1 - t) + GetGValue(CLR_HEADER_BG2) * t);
        int b = (int)(GetBValue(CLR_HEADER_BG) * (1 - t) + GetBValue(CLR_HEADER_BG2) * t);
        HPEN pen = CreatePen(PS_SOLID, 1, RGB(r, g, b));
        HPEN old = (HPEN)SelectObject(hdc, pen);
        MoveToEx(hdc, 0, y, nullptr);
        LineTo(hdc, width, y);
        SelectObject(hdc, old);
        DeleteObject(pen);
    }

    SetBkMode(hdc, TRANSPARENT);

    // Title
    SelectObject(hdc, g_hFontHeader);
    SetTextColor(hdc, CLR_HEADER_TEXT);
    RECT rcTitle = { MARGIN, 12, width - MARGIN, 42 };
    DrawTextW(hdc, L"Unicode \x2194 Bijoy Converter", -1, &rcTitle, DT_LEFT | DT_SINGLELINE);

    // Subtitle
    SelectObject(hdc, g_hFontSubtitle);
    SetTextColor(hdc, CLR_SUBTITLE);
    RECT rcSub = { MARGIN, 42, width - MARGIN, 60 };
    DrawTextW(hdc, L"Convert Bengali text between Unicode and Bijoy (SutonnyMJ) encoding", -1, &rcSub, DT_LEFT | DT_SINGLELINE);
}

// ============================================================
// Button hover tracking via subclass
// ============================================================
static LRESULT CALLBACK BtnSubclassProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam,
                                         UINT_PTR uIdSubclass, DWORD_PTR) {
    switch (msg) {
    case WM_MOUSEMOVE: {
        if (g_hoveredBtn != hWnd) {
            g_hoveredBtn = hWnd;
            InvalidateRect(hWnd, nullptr, TRUE);
            TRACKMOUSEEVENT tme = { sizeof(tme), TME_LEAVE, hWnd, 0 };
            TrackMouseEvent(&tme);
        }
        break;
    }
    case WM_MOUSELEAVE:
        if (g_hoveredBtn == hWnd) {
            g_hoveredBtn = nullptr;
            InvalidateRect(hWnd, nullptr, TRUE);
        }
        break;
    case WM_NCDESTROY:
        RemoveWindowSubclass(hWnd, BtnSubclassProc, uIdSubclass);
        break;
    }
    return DefSubclassProc(hWnd, msg, wParam, lParam);
}

// ============================================================
// Create all child controls
// ============================================================
static void CreateControls(HWND hWnd) {
    int y = HEADER_H + MARGIN;
    int contentW = WIN_W - 2 * MARGIN;

    // Input label
    g_hLabelInput = CreateWindowW(L"STATIC", L"Input (Unicode):",
        WS_CHILD | WS_VISIBLE | SS_LEFT,
        MARGIN, y, 250, LABEL_H, hWnd, (HMENU)IDC_STATIC_INPUT, g_hInst, nullptr);
    y += LABEL_H + 4;

    // Input edit
    g_hInputEdit = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"",
        WS_CHILD | WS_VISIBLE | ES_MULTILINE | ES_AUTOVSCROLL | ES_WANTRETURN | WS_VSCROLL | WS_TABSTOP,
        MARGIN, y, contentW, EDIT_H, hWnd, (HMENU)IDC_INPUT_EDIT, g_hInst, nullptr);
    y += EDIT_H + GAP;

    // Radio buttons + action buttons row
    int radioY = y + (BTN_H - RADIO_H) / 2;
    g_hRadioUni2Bij = CreateWindowW(L"BUTTON", L"Unicode \x2192 Bijoy",
        WS_CHILD | WS_VISIBLE | BS_AUTORADIOBUTTON | WS_GROUP | WS_TABSTOP,
        MARGIN, radioY, RADIO_W, RADIO_H, hWnd, (HMENU)IDC_RADIO_UNI2BIJ, g_hInst, nullptr);

    g_hRadioBij2Uni = CreateWindowW(L"BUTTON", L"Bijoy \x2192 Unicode",
        WS_CHILD | WS_VISIBLE | BS_AUTORADIOBUTTON,
        MARGIN + RADIO_W + 8, radioY, RADIO_W, RADIO_H, hWnd, (HMENU)IDC_RADIO_BIJ2UNI, g_hInst, nullptr);

    // Buttons on the right
    int btnX = WIN_W - MARGIN - BTN_W;
    g_hBtnClear = CreateWindowW(L"BUTTON", L"Clear",
        WS_CHILD | WS_VISIBLE | BS_OWNERDRAW | WS_TABSTOP,
        btnX, y, BTN_W, BTN_H, hWnd, (HMENU)IDC_BTN_CLEAR, g_hInst, nullptr);
    btnX -= BTN_W + 8;

    g_hBtnCopy = CreateWindowW(L"BUTTON", L"Copy Output",
        WS_CHILD | WS_VISIBLE | BS_OWNERDRAW | WS_TABSTOP,
        btnX, y, BTN_W, BTN_H, hWnd, (HMENU)IDC_BTN_COPY, g_hInst, nullptr);
    btnX -= BTN_W + 8;

    g_hBtnSwap = CreateWindowW(L"BUTTON", L"\x21C4 Swap",
        WS_CHILD | WS_VISIBLE | BS_OWNERDRAW | WS_TABSTOP,
        btnX, y, BTN_W, BTN_H, hWnd, (HMENU)IDC_BTN_SWAP, g_hInst, nullptr);
    btnX -= (BTN_W + 16) + 8;

    g_hBtnConvert = CreateWindowW(L"BUTTON", L"\x25B6 Convert",
        WS_CHILD | WS_VISIBLE | BS_OWNERDRAW | WS_TABSTOP,
        btnX, y, BTN_W + 16, BTN_H, hWnd, (HMENU)IDC_BTN_CONVERT, g_hInst, nullptr);
    y += BTN_H + GAP;

    // Output label
    g_hLabelOutput = CreateWindowW(L"STATIC", L"Output (Bijoy - SutonnyMJ):",
        WS_CHILD | WS_VISIBLE | SS_LEFT,
        MARGIN, y, 250, LABEL_H, hWnd, (HMENU)IDC_STATIC_OUTPUT, g_hInst, nullptr);
    y += LABEL_H + 4;

    // Output edit
    g_hOutputEdit = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"",
        WS_CHILD | WS_VISIBLE | ES_MULTILINE | ES_AUTOVSCROLL | ES_READONLY | WS_VSCROLL | WS_TABSTOP,
        MARGIN, y, contentW, EDIT_H, hWnd, (HMENU)IDC_OUTPUT_EDIT, g_hInst, nullptr);
    y += EDIT_H + GAP;

    // Hint
    g_hLabelHint = CreateWindowW(L"STATIC",
        L"English words will appear as gibberish in the preview due to SutonnyMJ font mapping, but the copied text will be correct.",
        WS_CHILD | WS_VISIBLE | SS_LEFT,
        MARGIN, y, contentW, 20, hWnd, (HMENU)IDC_STATIC_HINT, g_hInst, nullptr);

    // Set default radio
    SendMessageW(g_hRadioUni2Bij, BM_SETCHECK, BST_CHECKED, 0);

    // Subclass buttons for hover tracking
    SetWindowSubclass(g_hBtnConvert, BtnSubclassProc, 1, 0);
    SetWindowSubclass(g_hBtnSwap, BtnSubclassProc, 2, 0);
    SetWindowSubclass(g_hBtnCopy, BtnSubclassProc, 3, 0);
    SetWindowSubclass(g_hBtnClear, BtnSubclassProc, 4, 0);
}

// ============================================================
// Window procedure
// ============================================================
static LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: {
        LoadBijoyFont();

        g_hFontUI = CreateFontW(-14, 0, 0, 0, FW_NORMAL, 0, 0, 0,
            DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
        g_hFontUIBold = CreateFontW(-14, 0, 0, 0, FW_SEMIBOLD, 0, 0, 0,
            DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI Semibold");
        g_hFontHeader = CreateFontW(-22, 0, 0, 0, FW_BOLD, 0, 0, 0,
            DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
        g_hFontSubtitle = CreateFontW(-12, 0, 0, 0, FW_NORMAL, 0, 0, 0,
            DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
        g_hFontBtn = CreateFontW(-13, 0, 0, 0, FW_SEMIBOLD, 0, 0, 0,
            DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI Semibold");
        g_hFontUnicode = CreateFontW(-16, 0, 0, 0, FW_NORMAL, 0, 0, 0,
            DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Nirmala UI");
        if (g_bijoyFontLoaded) {
            // Try multiple strategies to create the SutonnyMJ font
            g_hFontBijoy = CreateFontW(-18, 0, 0, 0, FW_NORMAL, 0, 0, 0,
                ANSI_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"SutonnyMJ");

            bool fontValid = false;
            if (g_hFontBijoy) {
                HDC hdc = GetDC(nullptr);
                HFONT oldFont = (HFONT)SelectObject(hdc, g_hFontBijoy);
                wchar_t faceName[64] = {};
                GetTextFaceW(hdc, 64, faceName);
                SelectObject(hdc, oldFont);
                ReleaseDC(nullptr, hdc);
                if (wcscmp(faceName, L"SutonnyMJ") == 0) fontValid = true;
            }

            if (!fontValid) {
                if (g_hFontBijoy) DeleteObject(g_hFontBijoy);
                g_hFontBijoy = CreateFontW(-18, 0, 0, 0, FW_NORMAL, 0, 0, 0,
                    SYMBOL_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                    CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"SutonnyMJ");
            }
        }

        // Detect correct encoding for SutonnyMJ display
        if (g_hFontBijoy) {
            InitBijoyDisplayEncoding(g_hFontBijoy);
        }

        g_hBrushBg = CreateSolidBrush(CLR_BG_MAIN);
        g_hBrushPanel = CreateSolidBrush(CLR_PANEL_BG);
        g_hBrushEditBg = CreateSolidBrush(CLR_EDIT_BG);

        CreateControls(hWnd);

        // Set fonts on labels and radios
        SendMessageW(g_hLabelInput, WM_SETFONT, (WPARAM)g_hFontUIBold, TRUE);
        SendMessageW(g_hLabelOutput, WM_SETFONT, (WPARAM)g_hFontUIBold, TRUE);
        SendMessageW(g_hLabelHint, WM_SETFONT, (WPARAM)g_hFontUI, TRUE);
        SendMessageW(g_hRadioUni2Bij, WM_SETFONT, (WPARAM)g_hFontUI, TRUE);
        SendMessageW(g_hRadioBij2Uni, WM_SETFONT, (WPARAM)g_hFontUI, TRUE);

        UpdateFonts();
        return 0;
    }

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        RECT rc;
        GetClientRect(hWnd, &rc);

        // Fill background
        FillRect(hdc, &rc, g_hBrushBg);

        // Draw header
        DrawHeader(hdc, rc.right);

        EndPaint(hWnd, &ps);
        return 0;
    }

    case WM_ERASEBKGND:
        return 1; // we handle it in WM_PAINT

    case WM_CTLCOLORSTATIC: {
        HDC hdcStatic = (HDC)wParam;
        HWND hCtrl = (HWND)lParam;
        SetBkMode(hdcStatic, TRANSPARENT);

        if (hCtrl == g_hLabelInput || hCtrl == g_hLabelOutput) {
            SetTextColor(hdcStatic, CLR_LABEL_TEXT);
            return (LRESULT)g_hBrushBg;
        }
        if (hCtrl == g_hLabelHint) {
            SetTextColor(hdcStatic, CLR_HINT_TEXT);
            return (LRESULT)g_hBrushBg;
        }
        if (hCtrl == g_hRadioUni2Bij || hCtrl == g_hRadioBij2Uni) {
            SetTextColor(hdcStatic, CLR_LABEL_TEXT);
            return (LRESULT)g_hBrushBg;
        }
        return (LRESULT)g_hBrushBg;
    }

    case WM_CTLCOLOREDIT: {
        HDC hdcEdit = (HDC)wParam;
        SetTextColor(hdcEdit, RGB(20, 20, 20));
        SetBkColor(hdcEdit, CLR_EDIT_BG);
        return (LRESULT)g_hBrushEditBg;
    }

    case WM_DRAWITEM: {
        LPDRAWITEMSTRUCT dis = (LPDRAWITEMSTRUCT)lParam;
        if (dis->CtlType == ODT_BUTTON) {
            DrawButton(dis);
            return TRUE;
        }
        break;
    }

    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case IDC_RADIO_UNI2BIJ:
        case IDC_RADIO_BIJ2UNI:
            if (HIWORD(wParam) == BN_CLICKED) UpdateFonts();
            break;

        case IDC_BTN_CONVERT: {
            std::wstring input = GetEditText(g_hInputEdit);
            if (input.empty()) break;
            std::wstring output;
            if (IsUni2Bij()) {
                output = UnicodeToBijoy(input);
                output = BijoyForDisplay(output);
            } else {
                output = BijoyToUnicode(input);
            }
            SetWindowTextW(g_hOutputEdit, output.c_str());
            break;
        }

        case IDC_BTN_COPY:
            CopyToClipboard(hWnd, GetEditText(g_hOutputEdit));
            break;

        case IDC_BTN_CLEAR:
            SetWindowTextW(g_hInputEdit, L"");
            SetWindowTextW(g_hOutputEdit, L"");
            SetFocus(g_hInputEdit);
            break;

        case IDC_BTN_SWAP: {
            std::wstring inp = GetEditText(g_hInputEdit);
            std::wstring out = GetEditText(g_hOutputEdit);
            SetWindowTextW(g_hInputEdit, out.c_str());
            SetWindowTextW(g_hOutputEdit, inp.c_str());

            if (IsUni2Bij()) {
                SendMessageW(g_hRadioUni2Bij, BM_SETCHECK, BST_UNCHECKED, 0);
                SendMessageW(g_hRadioBij2Uni, BM_SETCHECK, BST_CHECKED, 0);
            } else {
                SendMessageW(g_hRadioBij2Uni, BM_SETCHECK, BST_UNCHECKED, 0);
                SendMessageW(g_hRadioUni2Bij, BM_SETCHECK, BST_CHECKED, 0);
            }
            UpdateFonts();
            break;
        }
        }
        break;

    case WM_GETMINMAXINFO: {
        LPMINMAXINFO mmi = (LPMINMAXINFO)lParam;
        mmi->ptMinTrackSize.x = 600;
        mmi->ptMinTrackSize.y = 550;
        break;
    }

    case WM_SIZE: {
        if (wParam == SIZE_MINIMIZED) break;
        int w = LOWORD(lParam);
        int h = HIWORD(lParam);
        int contentW = w - 2 * MARGIN;

        int y = HEADER_H + MARGIN;

        // Input label
        MoveWindow(g_hLabelInput, MARGIN, y, 250, LABEL_H, TRUE);
        y += LABEL_H + 4;

        // Calculate edit height dynamically
        int availH = h - HEADER_H - MARGIN * 2 - LABEL_H * 2 - 4 * 2 - BTN_H - GAP * 3 - 20;
        int editH = availH / 2;
        if (editH < 80) editH = 80;

        MoveWindow(g_hInputEdit, MARGIN, y, contentW, editH, TRUE);
        y += editH + GAP;

        // Radio + buttons row
        int radioY = y + (BTN_H - RADIO_H) / 2;
        MoveWindow(g_hRadioUni2Bij, MARGIN, radioY, RADIO_W, RADIO_H, TRUE);
        MoveWindow(g_hRadioBij2Uni, MARGIN + RADIO_W + 8, radioY, RADIO_W, RADIO_H, TRUE);

        int btnX = w - MARGIN - BTN_W;
        MoveWindow(g_hBtnClear, btnX, y, BTN_W, BTN_H, TRUE);
        btnX -= BTN_W + 8;
        MoveWindow(g_hBtnCopy, btnX, y, BTN_W, BTN_H, TRUE);
        btnX -= BTN_W + 8;
        MoveWindow(g_hBtnSwap, btnX, y, BTN_W, BTN_H, TRUE);
        btnX -= (BTN_W + 16) + 8;
        MoveWindow(g_hBtnConvert, btnX, y, BTN_W + 16, BTN_H, TRUE);
        y += BTN_H + GAP;

        // Output label
        MoveWindow(g_hLabelOutput, MARGIN, y, 250, LABEL_H, TRUE);
        y += LABEL_H + 4;

        MoveWindow(g_hOutputEdit, MARGIN, y, contentW, editH, TRUE);
        y += editH + GAP;

        MoveWindow(g_hLabelHint, MARGIN, y, contentW, 20, TRUE);

        InvalidateRect(hWnd, nullptr, TRUE);
        break;
    }

    case WM_CLOSE:
        DestroyWindow(hWnd);
        return 0;

    case WM_DESTROY:
        if (g_hFontUI) DeleteObject(g_hFontUI);
        if (g_hFontUIBold) DeleteObject(g_hFontUIBold);
        if (g_hFontHeader) DeleteObject(g_hFontHeader);
        if (g_hFontSubtitle) DeleteObject(g_hFontSubtitle);
        if (g_hFontBtn) DeleteObject(g_hFontBtn);
        if (g_hFontUnicode) DeleteObject(g_hFontUnicode);
        if (g_hFontBijoy) DeleteObject(g_hFontBijoy);
        if (g_hBrushBg) DeleteObject(g_hBrushBg);
        if (g_hBrushPanel) DeleteObject(g_hBrushPanel);
        if (g_hBrushEditBg) DeleteObject(g_hBrushEditBg);
        UnloadBijoyFont();
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hWnd, msg, wParam, lParam);
}

// ============================================================
// Entry point
// ============================================================
int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, LPWSTR, int nCmdShow) {
    g_hInst = hInstance;

    INITCOMMONCONTROLSEX icc = { sizeof(icc), ICC_STANDARD_CLASSES };
    InitCommonControlsEx(&icc);

    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hIcon = LoadIconW(hInstance, MAKEINTRESOURCEW(IDI_APPICON));
    if (!wc.hIcon) wc.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = nullptr;
    wc.lpszClassName = L"UnicodeBijoyConverter";
    wc.hIconSm = LoadIconW(hInstance, MAKEINTRESOURCEW(IDI_APPICON));
    if (!wc.hIconSm) wc.hIconSm = wc.hIcon;
    RegisterClassExW(&wc);

    // Calculate window size for desired client area
    RECT wr = { 0, 0, WIN_W, WIN_H };
    AdjustWindowRectEx(&wr, WS_OVERLAPPEDWINDOW, FALSE, 0);

    g_hWnd = CreateWindowExW(0, L"UnicodeBijoyConverter",
        L"Unicode \x2194 Bijoy Converter",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        wr.right - wr.left, wr.bottom - wr.top,
        nullptr, nullptr, hInstance, nullptr);

    ShowWindow(g_hWnd, nCmdShow);
    UpdateWindow(g_hWnd);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        if (!IsDialogMessageW(g_hWnd, &msg)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }
    return (int)msg.wParam;
}
