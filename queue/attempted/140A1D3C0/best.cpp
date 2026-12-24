// pm_api::PlatformInstance: creates a device on one adapter. It looks up (or makes) the adapter's entry for the API,
// asks the backend to create the device and records the new device in the entry's set; a failure on an adapter the
// description named is reported.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Node_140A1DA90
{
    Node_140A1DA90* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    char tValue[1];                         // 0x10
};

struct Map_140A1DA90
{
    unsigned long long nBuckets;            // 0x00
    Node_140A1DA90** ppBuckets;             // 0x08
    char pad0x10[0x20];
};

struct Owner_140A1DA90
{
    char pad0x00[0xD0];
    Map_140A1DA90 aMaps[1];                 // 0xD0
};

// The 64-bit finalizer of MurmurHash3.
static __forceinline unsigned long long HashKey(unsigned long long nKey)
{
    nKey ^= nKey >> 33;
    nKey *= 0xFF51AFD7ED558CCDull;
    nKey ^= nKey >> 33;
    nKey *= 0xC4CEB9FE1A85EC53ull;
    nKey ^= nKey >> 33;
    return nKey;
}

// Defined here with its body: the link saw that it leaves r11 alone.
// Returns the value stored under nKey in map nMap, or null.
// 0x0000000140A1DA90
static __declspec(noinline) void* sub_0000000140A1DA90(Owner_140A1DA90* pOwner, unsigned long long nKey, unsigned char nMap)
{
    Map_140A1DA90* pMap = &pOwner->aMaps[nMap];
    if (pMap->ppBuckets)
    {
        Node_140A1DA90** ppNode = &pMap->ppBuckets[HashKey(nKey) & (pMap->nBuckets - 1)];
        for (Node_140A1DA90* pNode = *ppNode; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppNode = &pNode->pNext;
        if (*ppNode)
            return (*ppNode)->tValue;
    }
    return nullptr;
}

struct BlzIntHashNode
{
    BlzIntHashNode* pNext;                          // +0x00
    unsigned long long nKey;                        // +0x08
};
struct BlzIntHashTable
{
    unsigned long long nBucketCount;                // +0x00
    BlzIntHashNode** ppBuckets;                     // +0x08
    unsigned long long nSize;                       // +0x10
    float fMaxLoadFactor;                           // +0x18
};
void sub_0000000140A1E3E0_Rehash(BlzIntHashTable* pMap, unsigned long long nRequested);   // 0x0000000140A1E3E0
struct Hash_1405BBDA0;
bool sub_0000000140A1E360(Hash_1405BBDA0* pHash);   // 0x0000000140A1E360

struct ErrorInfo_0000000140A2D530
{
    unsigned char nKind;                        // 0x00
    unsigned char nFlag;                        // 0x01
    int nValue;                                 // 0x04

    ErrorInfo_0000000140A2D530() {}
    ErrorInfo_0000000140A2D530(unsigned char k, unsigned char f, int n) : nKind(k), nFlag(f), nValue(n) {}
};

struct Adapter_140A1D5A0;
struct DeviceDesc_140A1D5A0;

struct Output_140A1D5A0
{
    unsigned long long nDevice;                 // 0x00
};

// The adapter's entry for one API: whether the API is supported there, and the devices made on it.
struct AdapterEntry_140A1D3C0
{
    char pad000[0x11];
    bool bSupported;                            // 0x11
    char pad012[0x1C8 - 0x12];
    BlzIntHashTable tDevices;                   // 0x1C8
};

struct Backend_140A1D5A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual ErrorInfo_0000000140A2D530 Create(Adapter_140A1D5A0* pAdapter, const DeviceDesc_140A1D5A0* pDesc, Output_140A1D5A0* pOut, AdapterEntry_140A1D3C0* pEntry);   // 0x10
};

struct PlatformInstance_140A1D5A0
{
    ErrorInfo_0000000140A2D530 sub_0000000140A15620(int nCode, const char* szWhere, ErrorInfo_0000000140A2D530 tInfo, const char* szWhat, ...);   // 0x0000000140A15620
    AdapterEntry_140A1D3C0* sub_0000000140A1D180(Adapter_140A1D5A0* pAdapter, unsigned char nApi);   // 0x0000000140A1D180
    ErrorInfo_0000000140A2D530 sub_0000000140A1D3C0(Adapter_140A1D5A0* pAdapter, unsigned char nApi, Backend_140A1D5A0* pBackend, const DeviceDesc_140A1D5A0* pDesc, Output_140A1D5A0* pOut, bool bNamed);
};

// 0x0000000140A1D3C0
ErrorInfo_0000000140A2D530 PlatformInstance_140A1D5A0::sub_0000000140A1D3C0(Adapter_140A1D5A0* pAdapter, unsigned char nApi, Backend_140A1D5A0* pBackend, const DeviceDesc_140A1D5A0* pDesc, Output_140A1D5A0* pOut, bool bNamed)
{
    ErrorInfo_0000000140A2D530 tResult;
    AdapterEntry_140A1D3C0* pEntry = (AdapterEntry_140A1D3C0*)sub_0000000140A1DA90((Owner_140A1DA90*)this, (unsigned long long)pAdapter, nApi);
    if (!pEntry)
    {
        pEntry = sub_0000000140A1D180(pAdapter, nApi);
        tResult.nKind = 1;
        tResult.nFlag = 0;
        tResult.nValue = 0;
    }
    else
    {
        tResult.nKind = 1;
        tResult.nFlag = 0;
        tResult.nValue = 0;
        if (!pEntry->bSupported)
            goto Report;
    }
    tResult = pBackend->Create(pAdapter, pDesc, pOut, pEntry);
    if (!tResult.nKind)
    {
        BlzIntHashTable* pSet = &pEntry->tDevices;
        BlzIntHashNode** ppBuckets = pSet->ppBuckets;
        if (!ppBuckets)
        {
            sub_0000000140A1E3E0_Rehash(pSet, pSet->nBucketCount);
            ppBuckets = pSet->ppBuckets;
        }
        const unsigned long long nKey = pOut->nDevice;
        BlzIntHashNode** ppNode = &ppBuckets[HashKey(nKey) & (pSet->nBucketCount - 1)];
        for (BlzIntHashNode* pNode = *ppNode; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppNode = &pNode->pNext;
        if (!*ppNode)
        {
            BlzIntHashNode* pNew = static_cast<BlzIntHashNode*>(sub_0000000140BB4BD0()->Allocate(sizeof(BlzIntHashNode), 16));
            pNew->pNext = nullptr;
            pNew->nKey = pOut->nDevice;
            *ppNode = pNew;
            ++pSet->nSize;
            sub_0000000140A1E360((Hash_1405BBDA0*)pSet);
        }
    }
Report:
    if (bNamed && tResult.nKind)
    {
        if (!pEntry->bSupported)
            sub_0000000140A15620(2, "pm_api::PlatformInstance::CreateDevice", tResult, "Unsupported API Backend");
        else
            sub_0000000140A15620(2, "pm_api::PlatformInstance::CreateDevice", tResult, "CreateDevice Failed");
    }
    return tResult;
}
