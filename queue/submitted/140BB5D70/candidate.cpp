struct HWND__;
struct HICON__;
struct tagPOINT { long x; long y; };
extern "C" __declspec(dllimport) long long GetWindowLongPtrW(HWND__* hWnd, int nIndex);
extern "C" __declspec(dllimport) int __stdcall GetCursorPos(tagPOINT* pPoint);
extern "C" __declspec(dllimport) long long __stdcall SendMessageW(HWND__* hWnd, unsigned int nMsg, unsigned long long wParam, long long lParam);
extern "C" __declspec(dllimport) HICON__* __stdcall SetCursor(HICON__* hCursor);

struct CursorSet_140BB5EF0
{
    HICON__** pCursors;                     // 0x00
    unsigned long long nFrames;            // 0x08
};
extern CursorSet_140BB5EF0* g_0000000141E538B8;   // 0x0000000141E538B8

// The window object kept in GWLP_USERDATA.
struct Window_140BB5D70
{
    char pad00[0xA8];
    CursorSet_140BB5EF0* pCursors;        // 0xA8
    unsigned long long nCursor;             // 0xB0
    char padB8[5];
    bool bCustomCursor;                     // 0xBD
};

// Switches the window between its own cursor set and the default one, and applies it now when the mouse is
// over the client area.
// 0x140BB5D70
void sub_0000000140BB5D70(HWND__* hWnd, bool bCustomCursor)
{
    HWND__* hWindow = hWnd;
    ((Window_140BB5D70*)GetWindowLongPtrW(hWindow, -21))->bCustomCursor = bCustomCursor;
    tagPOINT tPoint;
    if (GetCursorPos(&tPoint))
    {
        long long lParam = (long long)(unsigned int)((unsigned short)tPoint.x | ((unsigned int)(unsigned short)tPoint.y << 16));
        if (SendMessageW(hWindow, 0x84, 0, lParam) == 1)
        {
            Window_140BB5D70* pWindow = (Window_140BB5D70*)GetWindowLongPtrW(hWindow, -21);
            HICON__** pCursor;
            CursorSet_140BB5EF0* pTable = pWindow->pCursors;
            if (pWindow->bCustomCursor)
                pCursor = &pTable->pCursors[pWindow->nCursor % pTable->nFrames];
            else
                pCursor = g_0000000141E538B8->pCursors;
            SetCursor(*pCursor);
        }
    }
}
