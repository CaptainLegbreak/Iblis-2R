struct HWND__;
struct HMENU__;
struct tagRECT { long left, top, right, bottom; };
extern "C" __declspec(dllimport) long long __stdcall GetWindowLongPtrW(HWND__* hWnd, int nIndex);
extern "C" __declspec(dllimport) long __stdcall GetWindowLongW(HWND__* hWnd, int nIndex);
extern "C" __declspec(dllimport) long __stdcall SetWindowLongW(HWND__* hWnd, int nIndex, long nNewLong);
extern "C" __declspec(dllimport) HMENU__* __stdcall GetMenu(HWND__* hWnd);
extern "C" __declspec(dllimport) int __stdcall AdjustWindowRectEx(tagRECT* pRect, unsigned long nStyle, int bMenu, unsigned long nExStyle);
extern "C" __declspec(dllimport) int __stdcall SetWindowPos(HWND__* hWnd, HWND__* hWndInsertAfter, int x, int y, int cx, int cy, unsigned int nFlags);
void sub_0000000140BB57A0(void* hWnd, int nMessage, int nParam, long long nValue, void* pExtra);   // 0x0000000140BB57A0
// iblis: differs this caller passes the window's saved int sign-extended to 64 bits as the fourth argument

struct WindowData_140BB62D0
{
    char unk0x00[0x34];
    int x;                                  // 0x34
    int y;                                  // 0x38
    tagRECT rcWindowed;                     // 0x3C
    char unk0x4C[0x7C - 0x4C];
    int nPending;                           // 0x7C
    char unk0x80[0xBB - 0x80];
    bool bRestyling;                        // 0xBB
};

// Puts the window back into its framed windowed style: reports and clears the pending value, sets the caption,
// border and system-menu styles, then moves and sizes the frame around the saved windowed client rectangle.
// 0x0000000140BB62D0
void sub_0000000140BB62D0(HWND__* hWnd)
{
    WindowData_140BB62D0* pData = reinterpret_cast<WindowData_140BB62D0*>(GetWindowLongPtrW(hWnd, -21));   // GWLP_USERDATA
    long long nPending = pData->nPending;
    pData->nPending = 0;
    if ((int)nPending)
        sub_0000000140BB57A0(hWnd, 0x1C, 0, nPending, nullptr);
    pData->bRestyling = true;
    unsigned long nStyle = (GetWindowLongW(hWnd, -16) & 0x7F30FFFF) | 0xCF0000;   // GWL_STYLE, WS_OVERLAPPEDWINDOW
    unsigned long nExStyle = GetWindowLongW(hWnd, -20) | 0x300;                     // GWL_EXSTYLE, WS_EX_OVERLAPPEDWINDOW
    SetWindowLongW(hWnd, -16, nStyle);
    SetWindowLongW(hWnd, -20, nExStyle);
    pData->bRestyling = false;
    tagRECT rc = pData->rcWindowed;
    AdjustWindowRectEx(&rc, nStyle, GetMenu(hWnd) != nullptr, nExStyle);
    SetWindowPos(hWnd, nullptr, pData->x, pData->y, rc.right - rc.left, rc.bottom - rc.top, 0x20);   // SWP_FRAMECHANGED
}
