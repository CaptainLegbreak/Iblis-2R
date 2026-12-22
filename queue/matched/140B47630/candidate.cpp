extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pSRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pSRWLock);

struct Registry_140B36D20
{
    void* pUnused;                                                                    // 0x00
    void* (*pfnRegister)(void* pContext, void* pObject, void* pFirst, void* pSecond,
                        bool bFlag, const void* pThird, int nValue);                    // 0x08
    void* pContext;                                                                   // 0x10
};
// iblis: differs here the callback's result is used (it is the allocator's realloc hook)
Registry_140B36D20* sub_0000000140B2F040();   // 0x0000000140B2F040
// iblis: differs its first use as this registry; the accessor returns the shared object
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct Node_140B47630
{
    unsigned int nKey;                          // 0x00
    int nPad;
    int* pValues;                               // 0x08
    int nCount;                                 // 0x10
    int nCapacity;                              // 0x14
};

struct Inserted_140B47630
{
    Node_140B47630* pNode;
    bool bInserted;
};

struct Map_140B47630;
void sub_0000000140B489D0(Map_140B47630* pMap, Inserted_140B47630* pResult, unsigned int* pKey);   // 0x0000000140B489D0

struct Owner_140B47630
{
    char aUnk000[0x168];
    void* tLock;                                // 0x168
    char aMap[0x30];                            // 0x170
    unsigned int nNextId;                       // 0x1A0
};

struct Section_140B47630 { char a[0x28]; };
struct Guard_140B47630
{
    Section_140B47630* pLock;
    Guard_140B47630(Section_140B47630& t) : pLock(&t) { AcquireSRWLockExclusive(pLock); }
    ~Guard_140B47630() { ReleaseSRWLockExclusive(pLock); }
};

// Under the lock, takes the next id, inserts it into the map with a one-element list holding *pValue, and returns it.
// 0x0000000140B47630
unsigned int sub_0000000140B47630(Owner_140B47630* pThis, const int* pValue)
{
    Guard_140B47630 tGuard(*((Section_140B47630*)(&pThis->tLock)));
    unsigned int nId = pThis->nNextId++;
    Inserted_140B47630 tResult;
    unsigned int nKey = nId;
    sub_0000000140B489D0(reinterpret_cast<Map_140B47630*>(pThis->aMap), &tResult, &nKey);
    Node_140B47630* pNode = tResult.pNode;
    Registry_140B36D20* pRegistry = sub_0000000140B2F040();
    int* pValues = static_cast<int*>(pRegistry->pfnRegister(pRegistry->pContext, nullptr, (void*)0x20, (void*)4, false, g_00000001415F6C40, 0));
    pNode->pValues = pValues;
    pNode->nCapacity = 8;
    pValues[0] = *pValue;
    pNode->nCount = 1;
    return nId;
}
