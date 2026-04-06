#include "../Page.h"

HWND PageSettings_Create(HWND hParent, HINSTANCE hInst) {
    return CreateWindowExW(
        0,
        L"STATIC",
        L"Settings Page",
        WS_CHILD | WS_VISIBLE | SS_CENTER,
        20, 20, 300, 40,
        hParent,
        NULL,
        hInst,
        NULL
    );
}