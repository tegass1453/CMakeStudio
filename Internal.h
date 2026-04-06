#ifndef INTERNAL_H
#define INTERNAL_H

#include <windows.h>
#include "Page.h"

#define APP_CLASS_NAME      L"AppMainWindow"
#define APP_TITLE           L"My Refactored Win32 App"

#define PAGE_HOST_CLASS_NAME L"PageHostWindow"

#define ID_NAV_HOME         1001
#define ID_NAV_SETTINGS     1002
#define ID_NAV_ABOUT        1003

#define NAV_HEIGHT          48
#define NAV_BUTTON_WIDTH    120
#define NAV_BUTTON_HEIGHT   32
#define NAV_MARGIN          8

typedef struct AppState {
    HINSTANCE hInst;
    HWND hMainWnd;

    HWND btnHome;
    HWND btnSettings;
    HWND btnAbout;

    HWND hPageHost;
    HWND hCurrentPage;

    PageId currentPageId;
} AppState;

/* 全局状态 */
AppState* App_GetState(void);

/* 注册窗口类 */
BOOL RegisterMainWindowClass(HINSTANCE hInst);
BOOL RegisterPageHostClass(HINSTANCE hInst);

/* 布局和导航 */
void App_LayoutMainWindow(HWND hwnd);
void App_UpdateNavButtonState(void);
HWND App_CreatePageById(PageId pageId);

/* 主窗口初始化 */
void App_CreateMainChildren(HWND hwnd, HINSTANCE hInst);

/* 窗口过程 */
LRESULT CALLBACK MainWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK PageHostProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

#endif