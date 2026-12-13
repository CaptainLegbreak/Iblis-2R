// iblis: std:c++17
// Releases the handle's object under the global lock (a try-acquire first), then clears the handle.
struct _RTL_SRWLOCK { void* Ptr; };

extern "C" __declspec(dllimport) unsigned char TryAcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Handle_14097E700
{
    void* pObject;                      // 0x00
    void* pExtra;                       // 0x08
};

void sub_0000000140E1F440(void* pObject);   // 0x0000000140E1F440
extern _RTL_SRWLOCK g_0000000141E4F7D0;   // 0x0000000141E4F7D0

// 0x000000014097E700
void sub_000000014097E700(Handle_14097E700* pHandle)
{
    if (pHandle->pObject)
    {
        if (TryAcquireSRWLockExclusive(&g_0000000141E4F7D0) != 1)
            AcquireSRWLockExclusive(&g_0000000141E4F7D0);
        sub_0000000140E1F440(pHandle->pObject);
        ReleaseSRWLockExclusive(&g_0000000141E4F7D0);
    }
    pHandle->pObject = nullptr;
    pHandle->pExtra = nullptr;
}
