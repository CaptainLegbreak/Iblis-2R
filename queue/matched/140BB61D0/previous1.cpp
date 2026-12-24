// Sets the window's cursor clip rectangle from x, y, width and height, enables clipping for it, and re-applies the
// clip at once when the window is in the foreground and clipping is not suspended (0x140BB5890, inlined by LTCG).
struct HWND__;
struct tagPOINT
{
    long x;
    long y;
};
struct tagRECT
{
    long left;
    long top;
    long right;
    long bottom;
};
extern "C" __declspec(dllimport) long long GetWindowLongPtrW(HWND__* hWnd, int nIndex);
extern "C" __declspec(dllimport) int __stdcall ClientToScreen(HWND__* hWnd, tagPOINT* lpPoint);
extern "C" __declspec(dllimport) int __stdcall ClipCursor(const tagRECT* lpRect);
extern "C" __declspec(dllimport) HWND__* __stdcall GetForegroundWindow();

struct WindowData_140BB5890
{
    char unk0x00[0x4C];
    tagRECT rcClip;                         // 0x4C
    char unk0x5C[0xBC - 0x5C];
    bool bClipCursor;                       // 0xBC
};

struct ClipArea_140BB61D0
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C
};

extern bool g_0000000141F2E667;   // 0x0000000141F2E667

// LTCG inlined this (0x0000000140BB5890) into the function below.
inline void sub_0000000140BB5890(HWND__* hWnd, bool bClip)
{
    WindowData_140BB5890* pData = reinterpret_cast<WindowData_140BB5890*>(GetWindowLongPtrW(hWnd, -21));   // GWLP_USERDATA
    if (bClip && pData->bClipCursor)
    {
        tagRECT rcClip = pData->rcClip;
        ClientToScreen(hWnd, reinterpret_cast<tagPOINT*>(&rcClip.left));
        ClientToScreen(hWnd, reinterpret_cast<tagPOINT*>(&rcClip.right));
        ClipCursor(&rcClip);
    }
    else
    {
        ClipCursor(nullptr);
    }
    g_0000000141F2E667 = false;
}

// 0x0000000140BB61D0
void sub_0000000140BB61D0(HWND__* hWnd, const ClipArea_140BB61D0* pArea)
{
    int nLeft = pArea->nX;
    int nTop = pArea->nY;
    int nRight = pArea->nX + pArea->nWidth;
    int nBottom = pArea->nY + pArea->nHeight;
    WindowData_140BB5890* pData = reinterpret_cast<WindowData_140BB5890*>(GetWindowLongPtrW(hWnd, -21));
    pData->rcClip.left = nLeft;
    pData->rcClip.top = nTop;
    pData->rcClip.right = nRight;
    pData->rcClip.bottom = nBottom;
    if (reinterpret_cast<WindowData_140BB5890*>(GetWindowLongPtrW(hWnd, -21))->bClipCursor)
    {
        reinterpret_cast<WindowData_140BB5890*>(GetWindowLongPtrW(hWnd, -21))->bClipCursor = true;
        if (GetForegroundWindow() == hWnd && !g_0000000141F2E667)
        {
            sub_0000000140BB5890(hWnd, true);
        }
    }
}
