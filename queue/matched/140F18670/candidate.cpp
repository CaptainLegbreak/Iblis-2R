typedef void* HANDLE;
typedef unsigned long DWORD;
typedef int BOOL;
extern "C" __declspec(dllimport) DWORD __stdcall WaitForSingleObjectEx(HANDLE hHandle, DWORD dwMilliseconds, BOOL bAlertable);

inline DWORD ToWin32Timeout_140F18670(int nMs)
{
    if ((DWORD)nMs == 0xFFFFFFFF)
        return 0xFFFFFFFF;
    return (DWORD)nMs;
}

struct Event_140F18670 { HANDLE hEvent; };
struct Obj_140F18670 { void* p0; Event_140F18670* pEvent; };

// 0x0000000140F18670
bool sub_0000000140F18670(Obj_140F18670* pObj, int nTimeoutMs)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    return [&]() -> bool
    {
        return WaitForSingleObjectEx(pObj->pEvent->hEvent, ToWin32Timeout_140F18670(nTimeoutMs), 0) == 0;
    }();
}
