// 0x0000000141234290  bc sync_event.win32.cpp: the event's Set, asserting the Win32 call succeeded.
#include "D2Assert.h"

typedef int BOOL;
typedef void* HANDLE;
extern "C" __declspec(dllimport) BOOL __stdcall SetEvent(HANDLE hEvent);

struct SyncEvent
{
    HANDLE hEvent;   // +0x00
};

// 0x0000000141234290
void sub_0000000141234290(SyncEvent* pEvent)
{
    const BOOL bResult = SetEvent(pEvent->hEvent);
#line 30 "package_cache\\bc\\0.13.9\\src\\sync_event.win32.cpp"
    D2_ASSERT(bResult);
}
