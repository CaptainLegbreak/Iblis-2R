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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Node_1409AAE80
{
    Node_1409AAE80* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    char tValue[1];                         // 0x10
};

struct Map_1409AAE80
{
    unsigned long long nBuckets;            // 0x00
    Node_1409AAE80** ppBuckets;             // 0x08
    char pad0x10[0x20];
};

struct Owner_1409AAE80
{
    char pad0x00[0xD0];
    Map_1409AAE80 aMaps[1];                 // 0xD0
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
// 0x00000001409AAE80
static __declspec(noinline) void* sub_00000001409AAE80(Owner_1409AAE80* pOwner, unsigned long long nKey, unsigned char nMap)
{
    Map_1409AAE80* pMap = &pOwner->aMaps[nMap];
    if (pMap->ppBuckets)
    {
        Node_1409AAE80** ppNode = &pMap->ppBuckets[HashKey(nKey) & (pMap->nBuckets - 1)];
        for (Node_1409AAE80* pNode = *ppNode; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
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
void sub_00000001409AB7D0_Rehash(BlzIntHashTable* pMap, unsigned long long nRequested);   // 0x00000001409AB7D0
struct Hash_14054D2D0;
bool sub_00000001409AB750(Hash_14054D2D0* pHash);   // 0x00000001409AB750

struct ErrorInfo_00000001409BA920
{
    unsigned char nKind;                        // 0x00
    unsigned char nFlag;                        // 0x01
    int nValue;                                 // 0x04

    ErrorInfo_00000001409BA920() {}
    ErrorInfo_00000001409BA920(unsigned char k, unsigned char f, int n) : nKind(k), nFlag(f), nValue(n) {}
};

struct Adapter_1409AA990;
struct DeviceDesc_1409AA990;

struct Output_1409AA990
{
    unsigned long long nDevice;                 // 0x00
};

// The adapter's entry for one API: whether the API is supported there, and the devices made on it.
struct AdapterEntry_1409AA7B0
{
    char pad000[0x11];
    bool bSupported;                            // 0x11
    char pad012[0x1C8 - 0x12];
    BlzIntHashTable tDevices;                   // 0x1C8
};

struct Backend_1409AA990
{
    virtual void Slot0();
    virtual void Slot1();
    virtual ErrorInfo_00000001409BA920 Create(Adapter_1409AA990* pAdapter, const DeviceDesc_1409AA990* pDesc, Output_1409AA990* pOut, AdapterEntry_1409AA7B0* pEntry);   // 0x10
};

struct PlatformInstance_1409AA990
{
    ErrorInfo_00000001409BA920 sub_00000001409A2A10(int nCode, const char* szWhere, ErrorInfo_00000001409BA920 tInfo, const char* szWhat, ...);   // 0x00000001409A2A10
    AdapterEntry_1409AA7B0* sub_00000001409AA570(Adapter_1409AA990* pAdapter, unsigned char nApi);   // 0x00000001409AA570
    ErrorInfo_00000001409BA920 sub_00000001409AA7B0(Adapter_1409AA990* pAdapter, unsigned char nApi, Backend_1409AA990* pBackend, const DeviceDesc_1409AA990* pDesc, Output_1409AA990* pOut, bool bNamed);
};

// 0x00000001409AA7B0
ErrorInfo_00000001409BA920 PlatformInstance_1409AA990::sub_00000001409AA7B0(Adapter_1409AA990* pAdapter, unsigned char nApi, Backend_1409AA990* pBackend, const DeviceDesc_1409AA990* pDesc, Output_1409AA990* pOut, bool bNamed)
{
    ErrorInfo_00000001409BA920 tResult;
    AdapterEntry_1409AA7B0* pEntry = (AdapterEntry_1409AA7B0*)sub_00000001409AAE80((Owner_1409AAE80*)this, (unsigned long long)pAdapter, nApi);
    if (!pEntry)
    {
        pEntry = sub_00000001409AA570(pAdapter, nApi);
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
            sub_00000001409AB7D0_Rehash(pSet, pSet->nBucketCount);
            ppBuckets = pSet->ppBuckets;
        }
        const unsigned long long nKey = pOut->nDevice;
        BlzIntHashNode** ppNode = &ppBuckets[HashKey(nKey) & (pSet->nBucketCount - 1)];
        for (BlzIntHashNode* pNode = *ppNode; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppNode = &pNode->pNext;
        if (!*ppNode)
        {
            BlzIntHashNode* pNew = static_cast<BlzIntHashNode*>(sub_0000000140B3AC60()->Allocate(sizeof(BlzIntHashNode), 16));
            pNew->pNext = nullptr;
            pNew->nKey = pOut->nDevice;
            *ppNode = pNew;
            ++pSet->nSize;
            sub_00000001409AB750((Hash_14054D2D0*)pSet);
        }
    }
Report:
    if (bNamed && tResult.nKind)
    {
        if (!pEntry->bSupported)
            sub_00000001409A2A10(2, "pm_api::PlatformInstance::CreateDevice", tResult, "Unsupported API Backend");
        else
            sub_00000001409A2A10(2, "pm_api::PlatformInstance::CreateDevice", tResult, "CreateDevice Failed");
    }
    return tResult;
}
