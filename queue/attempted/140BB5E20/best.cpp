// Advances the window's animated-cursor frame (wrapping at the frame count) and, when the mouse is over the client
// area, sets the cursor: the current animation frame when animating, otherwise the default cursor.
struct HWND__;
struct HICON__;
struct tagPOINT
{
    long x;
    long y;
};
extern "C" __declspec(dllimport) long long GetWindowLongPtrW(HWND__* hWnd, int nIndex);
extern "C" __declspec(dllimport) int __stdcall GetCursorPos(tagPOINT* lpPoint);
extern "C" __declspec(dllimport) long long __stdcall SendMessageW(HWND__* hWnd, unsigned int Msg, unsigned long long wParam, long long lParam);
extern "C" __declspec(dllimport) HICON__* __stdcall SetCursor(HICON__* hCursor);

struct Cursor_140BB5E20
{
    HICON__* hCursor;
    void Apply() const { SetCursor(hCursor); }
};

struct CursorFrames_140BB5E20
{
    Cursor_140BB5E20* pFrames;                      // 0x00
    unsigned long long nCount;              // 0x08
};

struct WindowData_140BB5E20
{
    char unk0x00[0xA8];
    CursorFrames_140BB5E20* pCursorFrames;  // 0xA8
    unsigned long long nCursorFrame;        // 0xB0
    char unk0xB8[0xBD - 0xB8];
    bool bAnimatedCursor;                   // 0xBD
};

extern HICON__*** g_0000000141E538B8;   // 0x0000000141E538B8

// 0x0000000140BB5E20
void sub_0000000140BB5E20(HWND__* hWnd)
{
    WindowData_140BB5E20* pData = reinterpret_cast<WindowData_140BB5E20*>(GetWindowLongPtrW(hWnd, -21));   // GWLP_USERDATA
    ++pData->nCursorFrame;
    if (pData->nCursorFrame == pData->pCursorFrames->nCount)
        pData->nCursorFrame = 0;
    tagPOINT pt;
    int bOk = GetCursorPos(&pt);
    if (bOk)
    {
        long long lParam = (unsigned short)pt.x | ((unsigned int)(unsigned short)pt.y << 16);
        if (SendMessageW(hWnd, 0x84, 0, lParam) == 1)   // WM_NCHITTEST == HTCLIENT
        {
            WindowData_140BB5E20* pCur = reinterpret_cast<WindowData_140BB5E20*>(GetWindowLongPtrW(hWnd, -21));
            CursorFrames_140BB5E20* pFrames = pCur->pCursorFrames;
            if (pCur->bAnimatedCursor)
            {
                pFrames->pFrames[pCur->nCursorFrame % pFrames->nCount].Apply();
            }
            else
            {
                SetCursor(**g_0000000141E538B8);
            }
        }
    }
}
