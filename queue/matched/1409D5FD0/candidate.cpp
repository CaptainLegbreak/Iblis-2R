struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

enum Type_1409D5FD0 : unsigned char {};
enum Kind_1409D5FD0 : unsigned char {};

struct Info_1409D5FD0
{
    Type_1409D5FD0 nType;                   // 0x00
    Kind_1409D5FD0 nKind;                   // 0x01
    int nValue;                             // 0x04
    unsigned long long nData;               // 0x08
    unsigned long long nUnused10;           // 0x10, not filled in here
    unsigned long long nUnused18;           // 0x18

    Info_1409D5FD0() {}
};

struct Item_1409D5FD0
{
    char unk00[0x08];
    void* pUser;                            // 0x08
    void* pKey;                             // 0x10
    char* pText;                            // 0x18
    unsigned long long nTextSize;           // 0x20
    long long nTextCapacity;                // 0x28, negative: inline storage
    unsigned int nType : 2;                 // 0x30
    unsigned int nKind : 4;
    unsigned int nRest : 26;
    int nValue;                             // 0x34
    unsigned long long nData;               // 0x38
};

struct Context_1409D5FD0;
typedef void (*Callback_1409D5FD0)(void* pKey, Context_1409D5FD0* pContext, Info_1409D5FD0* pInfo, void** ppUser);

struct Context_1409D5FD0
{
    char unk000[0x10];
    IAllocator_415AEB00* pAllocator;        // 0x10
    char unk018[0x2C0 - 0x18];
    Callback_1409D5FD0 pfnOnRelease;        // 0x2C0
};

struct Guard_1409D5FD0
{
    Context_1409D5FD0* pContext;            // 0x00
    Item_1409D5FD0** ppItem;                // 0x08
    bool bActive;                           // 0x10

    ~Guard_1409D5FD0();
};

// While active, reports the guarded item to the context's release callback, frees its text and gives the item
// back to the context's allocator.
// 0x00000001409D5FD0
Guard_1409D5FD0::~Guard_1409D5FD0()
{
    if (!bActive)
        return;
    Context_1409D5FD0* pCtx = pContext;
    Item_1409D5FD0* pItem = *ppItem;
    if (!pItem)
        return;
    Info_1409D5FD0 tInfo;
    tInfo.nType = (Type_1409D5FD0)pItem->nType;
    tInfo.nKind = (Kind_1409D5FD0)pItem->nKind;
    tInfo.nValue = pItem->nValue;
    tInfo.nData = pItem->nData;
    if (pCtx->pfnOnRelease)
        pCtx->pfnOnRelease(pItem->pKey, pCtx, &tInfo, &pItem->pUser);
    IAllocator_415AEB00* pAllocator = pCtx->pAllocator;
    if (pItem->nTextCapacity >= 0)
    {
        char* pOld = pItem->pText;
        sub_0000000140B3AC60()->Free(pOld);
        pItem->pText = nullptr;
    }
    pAllocator->Free(pItem);
}
