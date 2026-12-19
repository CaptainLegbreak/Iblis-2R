// iblis: std:c++17
struct _RTL_SRWLOCK { void* Ptr; };

extern "C" __declspec(dllimport) unsigned char TryAcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Handle_14097E700
{
    void* pObject;                      // 0x00
    void* pExtra;                       // 0x08
};

struct Source_14097E830
{
    void (*pfnRelease)(Source_14097E830* pSource);   // 0x00
};

Source_14097E830* sub_0000000140E2A970(int nId, void* pArg);   // 0x0000000140E2A970
void* sub_0000000140E1ECA0(Source_14097E830* pSource);   // 0x0000000140E1ECA0
void* sub_0000000140E2AA00(void* pObject);   // 0x0000000140E2AA00
void sub_000000014097E700(Handle_14097E700* pHandle);   // 0x000000014097E700
extern _RTL_SRWLOCK g_0000000141E4F7D0;   // 0x0000000141E4F7D0

// Opens the handle: takes the object made from the source for nId (releasing the source), then, under the global
// lock, the object's companion. Clears the handle and returns false when either is missing.
// 0x000000014097E830
bool sub_000000014097E830(Handle_14097E700* pHandle, long long nId, void* pArg)
{
    void* pObject = nullptr;
    Source_14097E830* pSource = sub_0000000140E2A970((int)nId, pArg);
    if (pSource)
    {
        pObject = sub_0000000140E1ECA0(pSource);
        pSource->pfnRelease(pSource);
    }
    pHandle->pObject = pObject;
    if (pObject)
    {
        if (TryAcquireSRWLockExclusive(&g_0000000141E4F7D0) != 1)
            AcquireSRWLockExclusive(&g_0000000141E4F7D0);
        pHandle->pExtra = sub_0000000140E2AA00(pHandle->pObject);
        ReleaseSRWLockExclusive(&g_0000000141E4F7D0);
        if (pHandle->pExtra)
            return true;
    }
    sub_000000014097E700(pHandle);
    return false;
}
