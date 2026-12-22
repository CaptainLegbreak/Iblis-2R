// Switches a window's animated cursor: picks the cursor set (or the default set), restarts
// the frame timer on the window's timer queue at the right phase for the given time, and
// sets the current frame right away when the mouse is over the client area.

extern "C" __declspec(dllimport) long long __stdcall GetWindowLongPtrW(void* hWnd, int nIndex);
extern "C" __declspec(dllimport) void* __stdcall CreateTimerQueue(void);
extern "C" __declspec(dllimport) int __stdcall DeleteTimerQueueTimer(void* hTimerQueue, void* hTimer, void* hCompletionEvent);
extern "C" __declspec(dllimport) int __stdcall CreateTimerQueueTimer(void** phNewTimer, void* hTimerQueue, void (__stdcall* pfnCallback)(void*, unsigned char), void* pParameter, unsigned long nDueTime, unsigned long nPeriod, unsigned long nFlags);
struct tagPOINT { long x; long y; };
extern "C" __declspec(dllimport) int __stdcall GetCursorPos(tagPOINT* pPoint);
extern "C" __declspec(dllimport) long long __stdcall SendMessageW(void* hWnd, unsigned int nMsg, unsigned long long wParam, long long lParam);
extern "C" __declspec(dllimport) void* __stdcall SetCursor(void* hCursor);

struct CursorSet_140BB5EF0
{
    void** pCursors;
    unsigned long long nFrames;
    unsigned long long nPad;
    unsigned int nRate;
};

extern CursorSet_140BB5EF0* g_0000000141E538B8;   // 0x0000000141E538B8

void __stdcall sub_0000000140BB5E20(void* pParameter, unsigned char bTimerFired);   // 0x0000000140BB5E20

struct WindowData_140BB5EF0
{
    unsigned char aPad[0x98];
    void* hTimerQueue;                  // 0x98
    void* hTimer;                       // 0xA0
    CursorSet_140BB5EF0* pCursorSet;    // 0xA8
    unsigned long long nFrame;          // 0xB0
    unsigned char aPad2[5];
    bool bAnimated;                     // 0xBD
};

// 0x0000000140BB5EF0
void sub_0000000140BB5EF0(void* hWnd, CursorSet_140BB5EF0* pCursorSet, unsigned int nTime)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    [=]() mutable -> void
    {
        WindowData_140BB5EF0* pData = (WindowData_140BB5EF0*)GetWindowLongPtrW(hWnd, -21);
        if (pCursorSet == 0 || pCursorSet->nFrames == 0)
            pCursorSet = g_0000000141E538B8;
        if (pData->hTimerQueue == 0)
            pData->hTimerQueue = CreateTimerQueue();
        else if (pData->hTimer != 0)
        {
            DeleteTimerQueueTimer(pData->hTimerQueue, pData->hTimer, 0);
            pData->hTimer = 0;
        }
        pData->pCursorSet = pCursorSet;
        if (pCursorSet->nRate != 0xFFFFFFFF)
        {
            pData->nFrame = (nTime / pCursorSet->nRate) % pCursorSet->nFrames;
            CreateTimerQueueTimer(&pData->hTimer, pData->hTimerQueue, sub_0000000140BB5E20, hWnd, pCursorSet->nRate - nTime % pCursorSet->nRate, pCursorSet->nRate, 0x20);
        }

        tagPOINT tPoint;
        if (GetCursorPos(&tPoint) && SendMessageW(hWnd, 0x84, 0, (long long)(((unsigned short)tPoint.x) | ((unsigned long)((unsigned short)tPoint.y) << 16))) == 1)
        {
            WindowData_140BB5EF0* pWindow = (WindowData_140BB5EF0*)GetWindowLongPtrW(hWnd, -21);
            CursorSet_140BB5EF0* pSet = pWindow->pCursorSet;
            void** ppCursor = pWindow->bAnimated ? &pSet->pCursors[pWindow->nFrame % pSet->nFrames] : g_0000000141E538B8->pCursors;
            SetCursor(*ppCursor);
        }
    }();
}
