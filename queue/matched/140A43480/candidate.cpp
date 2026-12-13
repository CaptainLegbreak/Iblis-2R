struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Cache_140A43480;

struct CacheVtbl_140A43480
{
    void* pSlots[0xF];
    void (*pfnRemove)(Cache_140A43480* pCache, void* pKey, void* pExtra);   // 0x78
};

struct Cache_140A43480
{
    CacheVtbl_140A43480* pVtbl;             // 0x00
};

struct Request_140A43480
{
    void* p00;                              // 0x00
    void* pKey;                             // 0x08
    void* p10;                              // 0x10
    void* pResult;                          // 0x18
};

struct Object_140A43480
{
    char pad00[0x30];
    _RTL_SRWLOCK tLock;                     // 0x30
    char pad38[0x48];
    Cache_140A43480* pCache;                // 0x80
};

// A request that produced nothing has its key removed from the cache, under the lock.
// 0x0000000140A43480
void sub_0000000140A43480(Object_140A43480* pObject, Request_140A43480* pRequest)
{
    if (!pRequest->pResult)
    {
        AcquireSRWLockExclusive(&pObject->tLock);
        pObject->pCache->pVtbl->pfnRemove(pObject->pCache, pRequest->pKey, 0);
        ReleaseSRWLockExclusive(&pObject->tLock);
    }
}
