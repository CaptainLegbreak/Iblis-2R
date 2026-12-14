// Sets the object's current value under its lock, first waiting (50 ms naps) while another thread holds the object busy.
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* pSection);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct Object_140820570
{
    char unk0x00[0x30];
    void* pValue;                           // 0x30
    char unk0x38[0x88];
    char tLock[0x28];                       // 0xC0 (CRITICAL_SECTION)
    int bBusy;                              // 0xE8
    char unk0xEC[4];
    unsigned long long nOwnerThread;        // 0xF0
    unsigned long long nPending;            // 0xF8
};

inline bool TryAcquire_140820570(Object_140820570* pObject)
{
    EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(pObject->tLock));
    if (!pObject->bBusy || pObject->nOwnerThread == GetCurrentThreadId())
        return true;
    LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(pObject->tLock));
    return false;
}

// 0x0000000140820570
void sub_0000000140820570(Object_140820570* pObject, void* pValue)
{
    while (!TryAcquire_140820570(pObject))
        Sleep(50);
    pObject->pValue = pValue;
    pObject->nPending = 0;
    LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(pObject->tLock));
}
