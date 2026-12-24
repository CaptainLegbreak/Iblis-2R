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

struct WindowData_140BB5890
{
    char unk0x00[0x4C];
    tagRECT rcClip;                         // 0x4C
    char unk0x5C[0xBC - 0x5C];
    bool bClipCursor;                       // 0xBC
};
extern bool g_0000000141F2E667;   // 0x0000000141F2E667
extern "C" __declspec(dllimport) HWND__* __stdcall GetForegroundWindow();

// Inlined here (LTCG); the verified body of 0x0000000140BB5890.
inline void ApplyCursorClip_140BB5890(HWND__* hWnd, bool bClip)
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

// Turns cursor clipping on or off for the window. Turning it on applies the clip at once when the window is in the
// foreground and no clip update is pending; turning it off releases the cursor.
// 0x0000000140BB5C30
void sub_0000000140BB5C30(HWND__* hWnd, bool bEnable)
{
    WindowData_140BB5890* pData = reinterpret_cast<WindowData_140BB5890*>(GetWindowLongPtrW(hWnd, -21));   // GWLP_USERDATA
    if (bEnable)
    {
        pData->bClipCursor = true;
        if (GetForegroundWindow() == hWnd && !g_0000000141F2E667)
            ApplyCursorClip_140BB5890(hWnd, true);
    }
    else
    {
        ClipCursor(nullptr);
        pData->bClipCursor = false;
    }
}
