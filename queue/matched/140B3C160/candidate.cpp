struct HWND__ { int unused; };
typedef HWND__* HWND;
struct HMENU__ { int unused; };
typedef HMENU__* HMENU;
struct tagRECT { long left, top, right, bottom; };
struct tagSIZE { long cx, cy; };
struct WindowSize : tagSIZE { WindowSize(long nWidth, long nHeight) { cx = nWidth; cy = nHeight; } };

extern "C" __declspec(dllimport) long long __stdcall GetWindowLongPtrW(HWND hWnd, int nIndex);
extern "C" __declspec(dllimport) long __stdcall GetWindowLongW(HWND hWnd, int nIndex);
extern "C" __declspec(dllimport) HMENU __stdcall GetMenu(HWND hWnd);
extern "C" __declspec(dllimport) int __stdcall AdjustWindowRectEx(tagRECT* pRect, unsigned long nStyle, int bMenu, unsigned long nExStyle);
extern "C" __declspec(dllimport) int __stdcall SetWindowPos(HWND hWnd, HWND hWndInsertAfter, int x, int y, int cx, int cy, unsigned int nFlags);
extern "C" __declspec(dllimport) int __stdcall GetClientRect(HWND hWnd, tagRECT* pRect);

struct WindowData_140B3C160
{
    char pad0[0x3C];
    tagRECT tClient;                        // 0x3C
    char pad4C[0x7C - 0x4C];
    int bFullscreen;                        // 0x7C
};

// Resizes a windowed window so its client area is the given size and refreshes the cached client
// rectangle.
// 0x0000000140B3C160
void sub_0000000140B3C160(HWND hWnd, WindowSize tSize)
{
    if (((WindowData_140B3C160*)GetWindowLongPtrW(hWnd, -21))->bFullscreen != 0)
        return;
    unsigned long nStyle = GetWindowLongW(hWnd, -16);
    unsigned long nExStyle = GetWindowLongW(hWnd, -20);
    long long bMenu = GetMenu(hWnd) != 0;
    tagRECT tRect = { 0, 0, tSize.cx, tSize.cy };
    AdjustWindowRectEx(&tRect, nStyle, bMenu, nExStyle);
    SetWindowPos(hWnd, 0, 0, 0, tRect.right - tRect.left, tRect.bottom - tRect.top, 0xE);
    GetClientRect(hWnd, &((WindowData_140B3C160*)GetWindowLongPtrW(hWnd, -21))->tClient);
}
