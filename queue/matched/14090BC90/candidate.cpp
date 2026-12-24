// iblis: std:c++17
struct _RTL_SRWLOCK { void* Ptr; };

extern "C" __declspec(dllimport) unsigned char TryAcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Handle_14090BB60
{
    void* pObject;                      // 0x00
    void* pExtra;                       // 0x08
};

struct Source_14090BC90
{
    void (*pfnRelease)(Source_14090BC90* pSource);   // 0x00
};

Source_14090BC90* sub_0000000140DA66A0(int nId, void* pArg);   // 0x0000000140DA66A0
void* sub_0000000140D9A9D0(Source_14090BC90* pSource);   // 0x0000000140D9A9D0
void* sub_0000000140DA6730(void* pObject);   // 0x0000000140DA6730
void sub_000000014090BB60(Handle_14090BB60* pHandle);   // 0x000000014090BB60
extern _RTL_SRWLOCK g_0000000141D60520;   // 0x0000000141D60520

// Opens the handle: takes the object made from the source for nId (releasing the source), then, under the global
// lock, the object's companion. Clears the handle and returns false when either is missing.
// 0x000000014090BC90
bool sub_000000014090BC90(Handle_14090BB60* pHandle, long long nId, void* pArg)
{
    void* pObject = nullptr;
    Source_14090BC90* pSource = sub_0000000140DA66A0((int)nId, pArg);
    if (pSource)
    {
        pObject = sub_0000000140D9A9D0(pSource);
        pSource->pfnRelease(pSource);
    }
    pHandle->pObject = pObject;
    if (pObject)
    {
        if (TryAcquireSRWLockExclusive(&g_0000000141D60520) != 1)
            AcquireSRWLockExclusive(&g_0000000141D60520);
        pHandle->pExtra = sub_0000000140DA6730(pHandle->pObject);
        ReleaseSRWLockExclusive(&g_0000000141D60520);
        if (pHandle->pExtra)
            return true;
    }
    sub_000000014090BB60(pHandle);
    return false;
}
