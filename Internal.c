#include "Internal.h"

static AppState g_app = {0};

AppState* App_GetState(void) {
    return &g_app;
}

LRESULT CALLBACK PageHostProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    (void)wParam;
    (void)lParam;

    switch (msg) {
    case WM_ERASEBKGND:
        return 1;

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);

        RECT rc;
        GetClientRect(hwnd, &rc);

        HBRUSH bg = CreateSolidBrush(RGB(245, 246, 248));
        FillRect(hdc, &rc, bg);
        DeleteObject(bg);

        EndPaint(hwnd, &ps);
        return 0;
    }
    }

    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

BOOL RegisterPageHostClass(HINSTANCE hInst) {
    WNDCLASSW wc = {0};
    wc.lpfnWndProc = PageHostProc;
    wc.hInstance = hInst;
    wc.lpszClassName = PAGE_HOST_CLASS_NAME;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = NULL;

    return RegisterClassW(&wc) != 0;
}

BOOL RegisterMainWindowClass(HINSTANCE hInst) {
    WNDCLASSW wc = {0};
    wc.lpfnWndProc = MainWndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = APP_CLASS_NAME;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = NULL;

    return RegisterClassW(&wc) != 0;
}

void App_LayoutMainWindow(HWND hwnd) {
    AppState* app = App_GetState();

    RECT rc;
    GetClientRect(hwnd, &rc);

    int width = rc.right - rc.left;
    int height = rc.bottom - rc.top;

    int navY = (NAV_HEIGHT - NAV_BUTTON_HEIGHT) / 2;
    int x = NAV_MARGIN;

    if (app->btnHome) {
        MoveWindow(app->btnHome, x, navY, NAV_BUTTON_WIDTH, NAV_BUTTON_HEIGHT, TRUE);
        x += NAV_BUTTON_WIDTH + NAV_MARGIN;
    }

    if (app->btnSettings) {
        MoveWindow(app->btnSettings, x, navY, NAV_BUTTON_WIDTH, NAV_BUTTON_HEIGHT, TRUE);
        x += NAV_BUTTON_WIDTH + NAV_MARGIN;
    }

    if (app->btnAbout) {
        MoveWindow(app->btnAbout, x, navY, NAV_BUTTON_WIDTH, NAV_BUTTON_HEIGHT, TRUE);
    }

    if (app->hPageHost) {
        MoveWindow(
            app->hPageHost,
            0,
            NAV_HEIGHT,
            width,
            (height > NAV_HEIGHT ? height - NAV_HEIGHT : 0),
            TRUE
        );
    }

    if (app->hCurrentPage && app->hPageHost) {
        RECT hostRc;
        GetClientRect(app->hPageHost, &hostRc);

        MoveWindow(
            app->hCurrentPage,
            0,
            0,
            hostRc.right - hostRc.left,
            hostRc.bottom - hostRc.top,
            TRUE
        );
    }
}

void App_UpdateNavButtonState(void) {
    AppState* app = App_GetState();

    if (app->btnHome) {
        EnableWindow(app->btnHome, app->currentPageId != PAGE_HOME);
    }

    if (app->btnSettings) {
        EnableWindow(app->btnSettings, app->currentPageId != PAGE_SETTINGS);
    }

    if (app->btnAbout) {
        EnableWindow(app->btnAbout, app->currentPageId != PAGE_ABOUT);
    }
}

HWND App_CreatePageById(PageId pageId) {
    AppState* app = App_GetState();

    switch (pageId) {
    case PAGE_HOME:
        return PageHome_Create(app->hPageHost, app->hInst);

    case PAGE_SETTINGS:
        return PageSettings_Create(app->hPageHost, app->hInst);

    case PAGE_ABOUT:
        return PageAbout_Create(app->hPageHost, app->hInst);

    default:
        return NULL;
    }
}

void App_CreateMainChildren(HWND hwnd, HINSTANCE hInst) {
    AppState* app = App_GetState();

    app->btnHome = CreateWindowExW(
        0,
        L"BUTTON",
        L"Home",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        0, 0, 0, 0,
        hwnd,
        (HMENU)ID_NAV_HOME,
        hInst,
        NULL
    );

    app->btnSettings = CreateWindowExW(
        0,
        L"BUTTON",
        L"Settings",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        0, 0, 0, 0,
        hwnd,
        (HMENU)ID_NAV_SETTINGS,
        hInst,
        NULL
    );

    app->btnAbout = CreateWindowExW(
        0,
        L"BUTTON",
        L"About",
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        0, 0, 0, 0,
        hwnd,
        (HMENU)ID_NAV_ABOUT,
        hInst,
        NULL
    );

    app->hPageHost = CreateWindowExW(
        0,
        PAGE_HOST_CLASS_NAME,
        L"",
        WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN | WS_CLIPSIBLINGS,
        0, 0, 0, 0,
        hwnd,
        NULL,
        hInst,
        NULL
    );
}

LRESULT CALLBACK MainWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    AppState* app = App_GetState();

    switch (msg) {
    case WM_CREATE:
        app->hMainWnd = hwnd;
        App_CreateMainChildren(hwnd, ((LPCREATESTRUCT)lParam)->hInstance);
        return 0;

    case WM_SIZE:
        App_LayoutMainWindow(hwnd);
        return 0;

    case WM_COMMAND:
        switch (LOWORD(wParam)) {
        case ID_NAV_HOME:
            App_NavigateTo(PAGE_HOME);
            return 0;

        case ID_NAV_SETTINGS:
            App_NavigateTo(PAGE_SETTINGS);
            return 0;

        case ID_NAV_ABOUT:
            App_NavigateTo(PAGE_ABOUT);
            return 0;
        }
        return 0;

    case WM_ERASEBKGND:
        return 1;

    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);

        RECT rc;
        GetClientRect(hwnd, &rc);

        RECT navRc = rc;
        navRc.bottom = NAV_HEIGHT;

        HBRUSH navBrush = CreateSolidBrush(RGB(230, 233, 238));
        FillRect(hdc, &navRc, navBrush);
        DeleteObject(navBrush);

        HPEN pen = CreatePen(PS_SOLID, 1, RGB(200, 204, 210));
        HPEN oldPen = (HPEN)SelectObject(hdc, pen);

        MoveToEx(hdc, 0, NAV_HEIGHT - 1, NULL);
        LineTo(hdc, rc.right, NAV_HEIGHT - 1);

        SelectObject(hdc, oldPen);
        DeleteObject(pen);

        EndPaint(hwnd, &ps);
        return 0;
    }

    case WM_DESTROY:
        app->hCurrentPage = NULL;
        app->hPageHost = NULL;
        app->btnHome = NULL;
        app->btnSettings = NULL;
        app->btnAbout = NULL;
        app->hMainWnd = NULL;
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcW(hwnd, msg, wParam, lParam);
}