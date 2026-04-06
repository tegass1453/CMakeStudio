#include "../Page.h"

HWND PageHome_Create(HWND hParent, HINSTANCE hInst) {
    return CreateWindowExW(
        0,
        L"STATIC",
        L"Home Page",
        WS_CHILD | WS_VISIBLE | SS_CENTER,
        20, 20, 300, 40,
        hParent,
        NULL,
        hInst,
        NULL
    );
}