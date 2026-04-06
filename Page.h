#ifndef PAGE_H
#define PAGE_H

#include <windows.h>

typedef enum PageId {
    PAGE_NONE = 0,
    PAGE_HOME,
    PAGE_SETTINGS,
    PAGE_ABOUT
} PageId;

/* 页面创建函数：由 page/ 下各文件实现 */
HWND PageHome_Create(HWND hParent, HINSTANCE hInst);
HWND PageSettings_Create(HWND hParent, HINSTANCE hInst);
HWND PageAbout_Create(HWND hParent, HINSTANCE hInst);

/* 页面切换 API：页面内部也可以调用 */
BOOL App_NavigateTo(PageId pageId);

/* 可选：页面里需要主窗口时可用 */
HWND App_GetMainWindow(void);

#endif