// Starts an asynchronous read from the dynamic container by its 16-byte key: takes a request from the pool (under
// the lock), hands it to the store, and when the store did not keep the request, returns it to the pool and calls
// the completion callback at once on success. Returns the error mapped to its category.
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
struct sub_0000000140BC7BB0_Object;
void* sub_0000000140BC8000(sub_0000000140BC7BB0_Object*); // 0x0000000140BC8000
void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180
unsigned char sub_0000000140B31BB0(unsigned int nGroup);   // 0x0000000140B31BB0

struct Key_140B4DA20
{
    unsigned long long aWords[2];
};
struct Data_140B4DA20
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
};
struct Store_140B4DA20;
struct Container_140B4DA20;
typedef void (*Done_140B4DA20)(void* pContext, unsigned int nError);
struct Request_140B4DA20
{
    Container_140B4DA20* pOwner;            // 0x00
    char pad08[0x18];
    Done_140B4DA20 pfnDone;                 // 0x20
    void* pContext;                         // 0x28
};
unsigned int sub_0000000140B5F290(Store_140B4DA20* pStore, Key_140B4DA20* pKey, Data_140B4DA20* pData, void* pInfo,
    void** ppHandle, void* pUnused, Request_140B4DA20* pRequest);   // 0x0000000140B5F290

struct Container_140B4DA20
{
    char aUnk00[0x10];
    char tPool[0x98];                       // 0x10
    void* tLock;                            // 0xA8 (SRWLOCK)
    char aUnkB0[0x20];
    Store_140B4DA20* pStore;                // 0xD0
};

// 0x0000000140B4DA20
unsigned char sub_0000000140B4DA20(Container_140B4DA20* pThis, const Key_140B4DA20* pKey, void* pInfo, void* pData,
    unsigned int nSize, Done_140B4DA20 pfnDone, void* pContext)
{
    AcquireSRWLockExclusive(&pThis->tLock);
    Request_140B4DA20* pRequest = (Request_140B4DA20*)sub_0000000140BC8000((sub_0000000140BC7BB0_Object*)pThis->tPool);
    ReleaseSRWLockExclusive(&pThis->tLock);
    pRequest->pContext = pContext;
    pRequest->pOwner = pThis;
    pRequest->pfnDone = pfnDone;
    Key_140B4DA20 tKey = *pKey;
    Data_140B4DA20 tData = { pData, nSize };
    void* hHandle;
    void* pUnused;
    unsigned int nError = sub_0000000140B5F290(pThis->pStore, &tKey, &tData, pInfo, &hHandle, pUnused, pRequest);
    if (!hHandle)
    {
        AcquireSRWLockExclusive(&pThis->tLock);
        sub_0000000140BC8180(pThis->tPool, (char*)pRequest);
        ReleaseSRWLockExclusive(&pThis->tLock);
        if (!nError)
            pfnDone(pContext, 0);
    }
    return sub_0000000140B31BB0(nError);
}
