// Event-based condition wait: resets the event, leaves the lock, waits on the event (a timeout of -1 means 1000 ms),
// takes the lock again and reports whether the event was signalled.
typedef void* HANDLE;
struct _RTL_CRITICAL_SECTION;

extern "C" __declspec(dllimport) int __stdcall ResetEvent(HANDLE hEvent);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(HANDLE hHandle, unsigned long nMilliseconds);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* pSection);

struct EventCondition_1407F0980
{
    HANDLE hEvent;
};

// 0x00000001407F0980
int sub_00000001407F0980(EventCondition_1407F0980* pCondition, _RTL_CRITICAL_SECTION* pLock, unsigned long nTimeout)
{
    ResetEvent(pCondition->hEvent);
    LeaveCriticalSection(pLock);
    unsigned long nResult = WaitForSingleObject(pCondition->hEvent, nTimeout == 0xFFFFFFFF ? 1000 : nTimeout);
    EnterCriticalSection(pLock);
    return nResult == 0;
}
