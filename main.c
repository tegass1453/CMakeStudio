#include <windows.h>
#include "Page.h"
#include "Internal.h"

HWND App_GetMainWindow(void) {
    return App_GetState()->hMainWnd;
}

BOOL App_NavigateTo(PageId pageId) {
    AppState* app = App_GetState();

    if (pageId == PAGE_NONE) {
        return FALSE;
    }

    if (!app->hMainWnd || !app->hPageHost) {
        return FALSE;
    }

    if (app->currentPageId == pageId && app->hCurrentPage) {
        return TRUE;
    }

    HWND hNewPage = App_CreatePageById(pageId);
    if (!hNewPage) {
        MessageBoxW(app->hMainWnd, L"页面创建失败", L"错误", MB_OK | MB_ICONERROR);
        return FALSE;
    }

    RECT rc;
    GetClientRect(app->hPageHost, &rc);

    SetParent(hNewPage, app->hPageHost);

    MoveWindow(
        hNewPage,
        0,
        0,
        rc.right - rc.left,
        rc.bottom - rc.top,
        FALSE
    );

    ShowWindow(hNewPage, SW_SHOW);

    if (app->hCurrentPage) {
        DestroyWindow(app->hCurrentPage);
        app->hCurrentPage = NULL;
    }

    app->hCurrentPage = hNewPage;
    app->currentPageId = pageId;

    App_UpdateNavButtonState();
    InvalidateRect(app->hPageHost, NULL, TRUE);
    UpdateWindow(app->hPageHost);

    return TRUE;
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PWSTR pCmdLine, int nCmdShow) {
    (void)hPrevInstance;
    (void)pCmdLine;

    AppState* app = App_GetState();
    app->hInst = hInstance;

    if (!RegisterPageHostClass(hInstance)) {
        MessageBoxW(NULL, L"注册页面宿主类失败", L"错误", MB_OK | MB_ICONERROR);
        return 0;
    }

    if (!RegisterMainWindowClass(hInstance)) {
        MessageBoxW(NULL, L"注册主窗口类失败", L"错误", MB_OK | MB_ICONERROR);
        return 0;
    }

    HWND hwnd = CreateWindowExW(
        0,
        APP_CLASS_NAME,
        APP_TITLE,
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN | WS_CLIPSIBLINGS,
        CW_USEDEFAULT, CW_USEDEFAULT,
        1200, 800,
        NULL, NULL,
        hInstance,
        NULL
    );

    if (!hwnd) {
        MessageBoxW(NULL, L"创建主窗口失败", L"错误", MB_OK | MB_ICONERROR);
        return 0;
    }

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    App_LayoutMainWindow(hwnd);

    if (!App_NavigateTo(PAGE_HOME)) {
        MessageBoxW(hwnd, L"默认页面加载失败", L"错误", MB_OK | MB_ICONERROR);
    }

    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return (int)msg.wParam;
}