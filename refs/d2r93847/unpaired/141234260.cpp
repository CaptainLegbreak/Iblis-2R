// 0x0000000141234260  bc sync_event.win32.cpp: the event's Reset, asserting the Win32 call succeeded.
#include "D2Assert.h"

typedef int BOOL;
typedef void* HANDLE;
extern "C" __declspec(dllimport) BOOL __stdcall ResetEvent(HANDLE hEvent);

struct SyncEvent
{
    HANDLE hEvent;   // +0x00
};

// 0x0000000141234260
void sub_0000000141234260(SyncEvent* pEvent)
{
    const BOOL bResult = ResetEvent(pEvent->hEvent);
#line 37 "package_cache\\bc\\0.13.9\\src\\sync_event.win32.cpp"
    D2_ASSERT(bResult);
}
