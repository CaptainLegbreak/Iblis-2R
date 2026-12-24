extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pSRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pSRWLock);

struct Registry_140ABCD60
{
    void* pUnused;                                                                    // 0x00
    void* (*pfnRegister)(void* pContext, void* pObject, void* pFirst, void* pSecond,
                        bool bFlag, const void* pThird, int nValue);                    // 0x08
    void* pContext;                                                                   // 0x10
};
// iblis: differs here the callback's result is used (it is the allocator's realloc hook)
Registry_140ABCD60* sub_0000000140AB5FD0();   // 0x0000000140AB5FD0
// iblis: differs its first use as this registry; the accessor returns the shared object

struct Node_140ACD6D0
{
    unsigned int nKey;                          // 0x00
    int nPad;
    int* pValues;                               // 0x08
    int nCount;                                 // 0x10
    int nCapacity;                              // 0x14
};

struct InsertResult_140ACEA70
{
    Node_140ACD6D0* pNode;
    bool bInserted;
};

struct HashMap_140ACC4F0;
struct HashMap_140ACC4F0
{
    InsertResult_140ACEA70* Insert(InsertResult_140ACEA70* pResult, const unsigned int& rKey);   // 0x0000000140ACEA70
};

struct Owner_140ACD6D0
{
    char aUnk000[0x168];
    void* tLock;                                // 0x168
    char aMap[0x30];                            // 0x170
    unsigned int nNextId;                       // 0x1A0
};

struct Section_140ACD6D0 { char a[0x28]; };
struct Guard_140ACD6D0
{
    Section_140ACD6D0* pLock;
    Guard_140ACD6D0(Section_140ACD6D0& t) : pLock(&t) { AcquireSRWLockExclusive(pLock); }
    ~Guard_140ACD6D0() { ReleaseSRWLockExclusive(pLock); }
};

// Under the lock, takes the next id, inserts it into the map with a one-element list holding *pValue, and returns it.
// 0x0000000140ACD6D0
unsigned int sub_0000000140ACD6D0(Owner_140ACD6D0* pThis, const int* pValue)
{
    Guard_140ACD6D0 tGuard(*((Section_140ACD6D0*)(&pThis->tLock)));
    unsigned int nId = pThis->nNextId++;
    InsertResult_140ACEA70 tResult;
    unsigned int nKey = nId;
    (reinterpret_cast<HashMap_140ACC4F0*>(pThis->aMap))->Insert(&tResult, *(const unsigned int*)(&nKey));
    Node_140ACD6D0* pNode = tResult.pNode;
    Registry_140ABCD60* pRegistry = sub_0000000140AB5FD0();
    int* pValues = static_cast<int*>(pRegistry->pfnRegister(pRegistry->pContext, nullptr, (void*)0x20, (void*)4, false, "", 0));
    pNode->pValues = pValues;
    pNode->nCapacity = 8;
    pValues[0] = *pValue;
    pNode->nCount = 1;
    return nId;
}
