// Closes the window: stops its repeat timer if one is running, then destroys it.
// The two unnamed imports are read from what they do: the first takes the timer queue made by the
// no-argument call next door, the timer and a null completion event; the second takes only the window.
struct HWND__;
extern "C" __declspec(dllimport) long long GetWindowLongPtrW(HWND__* hWnd, int nIndex);
extern "C" __declspec(dllimport) int __stdcall DeleteTimerQueueTimer(void* hTimerQueue, void* hTimer, void* hCompletionEvent);   // 0x00000001415DC490
extern "C" __declspec(dllimport) int __stdcall DestroyWindow(HWND__* hWnd);   // 0x00000001415DCE08

struct WindowState_0000000140BB5D10
{
    char unk0x00[0x98];
    void* hTimerQueue;   // 0x98
    void* hTimer;   // 0xA0
};

// 0x0000000140BB5D10
int sub_0000000140BB5D10(HWND__* hWnd)
{
    WindowState_0000000140BB5D10* pState = (WindowState_0000000140BB5D10*)GetWindowLongPtrW(hWnd, -21);
    if (pState->hTimer)
    {
        DeleteTimerQueueTimer(pState->hTimerQueue, pState->hTimer, 0);
        pState->hTimer = 0;
    }
    return DestroyWindow(hWnd);
}
