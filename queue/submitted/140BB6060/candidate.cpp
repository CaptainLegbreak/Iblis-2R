struct HWND__ { int unused; };
typedef HWND__* HWND;
struct HMENU__ { int unused; };
typedef HMENU__* HMENU;
struct tagRECT { long left, top, right, bottom; };
struct tagPOINT { long x, y; };
struct tagSIZE { long cx, cy; };
struct WindowSize : tagSIZE { WindowSize(long nWidth, long nHeight) { cx = nWidth; cy = nHeight; } };

extern "C" __declspec(dllimport) long long __stdcall GetWindowLongPtrW(HWND hWnd, int nIndex);
extern "C" __declspec(dllimport) long __stdcall GetWindowLongW(HWND hWnd, int nIndex);
extern "C" __declspec(dllimport) HMENU __stdcall GetMenu(HWND hWnd);
extern "C" __declspec(dllimport) int __stdcall AdjustWindowRectEx(tagRECT* pRect, unsigned long nStyle, int bMenu, unsigned long nExStyle);
extern "C" __declspec(dllimport) int __stdcall SetWindowPos(HWND hWnd, HWND hWndInsertAfter, int x, int y, int cx, int cy, unsigned int nFlags);
extern "C" __declspec(dllimport) int __stdcall GetClientRect(HWND hWnd, tagRECT* pRect);
extern "C" __declspec(dllimport) HWND __stdcall GetForegroundWindow();
extern "C" __declspec(dllimport) int __stdcall ClientToScreen(HWND hWnd, tagPOINT* pPoint);
extern "C" __declspec(dllimport) int __stdcall ClipCursor(const tagRECT* pRect);

extern bool g_0000000141F2E667;   // 0x0000000141F2E667

struct WindowData_140BB6060
{
    char pad0[0x3C];
    tagRECT tClient;                        // 0x3C
    tagRECT tClip;                          // 0x4C
    char pad5C[0x7C - 0x5C];
    int bFullscreen;                        // 0x7C
    char pad80[0xBC - 0x80];
    bool bClipCursor;                       // 0xBC
};

// Resizes a windowed window so its client area is the given size, refreshes the cached client rectangle and, when
// cursor clipping is on and the window is in front, clips the cursor to the clip rectangle.
// 0x0000000140BB6060
void sub_0000000140BB6060(HWND hWnd, WindowSize tSize)
{
    if (((WindowData_140BB6060*)GetWindowLongPtrW(hWnd, -21))->bFullscreen != 0)
        return;
    unsigned long nStyle = GetWindowLongW(hWnd, -16);
    unsigned long nExStyle = GetWindowLongW(hWnd, -20);
    long long bMenu = GetMenu(hWnd) != 0;
    tagRECT tRect = { 0, 0, tSize.cx, tSize.cy };
    AdjustWindowRectEx(&tRect, nStyle, bMenu, nExStyle);
    SetWindowPos(hWnd, 0, 0, 0, tRect.right - tRect.left, tRect.bottom - tRect.top, 0xE);
    WindowData_140BB6060* pData = (WindowData_140BB6060*)GetWindowLongPtrW(hWnd, -21);
    GetClientRect(hWnd, &pData->tClient);
    if (pData->bClipCursor && GetForegroundWindow() == hWnd)
    {
        WindowData_140BB6060* pCurrent = (WindowData_140BB6060*)GetWindowLongPtrW(hWnd, -21);
        if (pCurrent->bClipCursor)
        {
            tagRECT tClip = pCurrent->tClip;
            ClientToScreen(hWnd, (tagPOINT*)&tClip.left);
            ClientToScreen(hWnd, (tagPOINT*)&tClip.right);
            ClipCursor(&tClip);
        }
        else
            ClipCursor(0);
        g_0000000141F2E667 = false;
    }
}
