// Starts an asynchronous read from the dynamic container by its 16-byte key: takes a request from the pool (under
// the lock), hands it to the store, and when the store did not keep the request, returns it to the pool and calls
// the completion callback at once on success. Returns the error mapped to its category.
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
struct sub_0000000140B4D810_Object;
void* sub_0000000140B4DC60(sub_0000000140B4D810_Object*); // 0x0000000140B4DC60
void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0
unsigned char sub_0000000140AB7BF0(unsigned int nGroup);   // 0x0000000140AB7BF0

struct Key_140AD3AC0
{
    unsigned long long aWords[2];
};
struct Data_140AD3AC0
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
};
struct Store_140AD3AC0;
struct Container_140AD3AC0;
typedef void (*Done_140AD3AC0)(void* pContext, unsigned int nError);
struct Request_140AD3AC0
{
    Container_140AD3AC0* pOwner;            // 0x00
    char pad08[0x18];
    Done_140AD3AC0 pfnDone;                 // 0x20
    void* pContext;                         // 0x28
};
unsigned int sub_0000000140AE5330(Store_140AD3AC0* pStore, Key_140AD3AC0* pKey, Data_140AD3AC0* pData, void* pInfo,
    void** ppHandle, void* pUnused, Request_140AD3AC0* pRequest);   // 0x0000000140AE5330

struct Container_140AD3AC0
{
    char aUnk00[0x10];
    char tPool[0x98];                       // 0x10
    void* tLock;                            // 0xA8 (SRWLOCK)
    char aUnkB0[0x20];
    Store_140AD3AC0* pStore;                // 0xD0
};

// 0x0000000140AD3AC0
unsigned char sub_0000000140AD3AC0(Container_140AD3AC0* pThis, const Key_140AD3AC0* pKey, void* pInfo, void* pData,
    unsigned int nSize, Done_140AD3AC0 pfnDone, void* pContext)
{
    AcquireSRWLockExclusive(&pThis->tLock);
    Request_140AD3AC0* pRequest = (Request_140AD3AC0*)sub_0000000140B4DC60((sub_0000000140B4D810_Object*)pThis->tPool);
    ReleaseSRWLockExclusive(&pThis->tLock);
    pRequest->pContext = pContext;
    pRequest->pOwner = pThis;
    pRequest->pfnDone = pfnDone;
    Key_140AD3AC0 tKey = *pKey;
    Data_140AD3AC0 tData = { pData, nSize };
    void* hHandle;
    void* pUnused;
    unsigned int nError = sub_0000000140AE5330(pThis->pStore, &tKey, &tData, pInfo, &hHandle, pUnused, pRequest);
    if (!hHandle)
    {
        AcquireSRWLockExclusive(&pThis->tLock);
        sub_0000000140B4DDE0(pThis->tPool, (char*)pRequest);
        ReleaseSRWLockExclusive(&pThis->tLock);
        if (!nError)
            pfnDone(pContext, 0);
    }
    return sub_0000000140AB7BF0(nError);
}
