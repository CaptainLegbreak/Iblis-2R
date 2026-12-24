// iblis: std:c++17
// Releases the handle's object under the global lock (a try-acquire first), then clears the handle.
struct _RTL_SRWLOCK { void* Ptr; };

extern "C" __declspec(dllimport) unsigned char TryAcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Handle_14090BB60
{
    void* pObject;                      // 0x00
    void* pExtra;                       // 0x08
};

void sub_0000000140D9B170(void* pObject);   // 0x0000000140D9B170
extern _RTL_SRWLOCK g_0000000141D60520;   // 0x0000000141D60520

// 0x000000014090BB60
void sub_000000014090BB60(Handle_14090BB60* pHandle)
{
    if (pHandle->pObject)
    {
        if (TryAcquireSRWLockExclusive(&g_0000000141D60520) != 1)
            AcquireSRWLockExclusive(&g_0000000141D60520);
        sub_0000000140D9B170(pHandle->pObject);
        ReleaseSRWLockExclusive(&g_0000000141D60520);
    }
    pHandle->pObject = nullptr;
    pHandle->pExtra = nullptr;
}
