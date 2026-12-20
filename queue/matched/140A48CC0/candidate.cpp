struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

enum Type_140A48CC0 : unsigned char {};
enum Kind_140A48CC0 : unsigned char {};

struct Info_140A48CC0
{
    Type_140A48CC0 nType;                   // 0x00
    Kind_140A48CC0 nKind;                   // 0x01
    int nValue;                             // 0x04
    unsigned long long nData;               // 0x08
    unsigned long long nUnused10;           // 0x10, not filled in here
    unsigned long long nUnused18;           // 0x18

    Info_140A48CC0() {}
};

struct Item_140A48CC0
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

struct Context_140A48CC0;
typedef void (*Callback_140A48CC0)(void* pKey, Context_140A48CC0* pContext, Info_140A48CC0* pInfo, void** ppUser);

struct Context_140A48CC0
{
    char unk000[0x10];
    IAllocator_415AEB00* pAllocator;        // 0x10
    char unk018[0x2C0 - 0x18];
    Callback_140A48CC0 pfnOnRelease;        // 0x2C0
};

struct Guard_140A48CC0
{
    Context_140A48CC0* pContext;            // 0x00
    Item_140A48CC0** ppItem;                // 0x08
    bool bActive;                           // 0x10

    ~Guard_140A48CC0();
};

// While active, reports the guarded item to the context's release callback, frees its text and gives the item
// back to the context's allocator.
// 0x0000000140A48CC0
Guard_140A48CC0::~Guard_140A48CC0()
{
    if (!bActive)
        return;
    Context_140A48CC0* pCtx = pContext;
    Item_140A48CC0* pItem = *ppItem;
    if (!pItem)
        return;
    Info_140A48CC0 tInfo;
    tInfo.nType = (Type_140A48CC0)pItem->nType;
    tInfo.nKind = (Kind_140A48CC0)pItem->nKind;
    tInfo.nValue = pItem->nValue;
    tInfo.nData = pItem->nData;
    if (pCtx->pfnOnRelease)
        pCtx->pfnOnRelease(pItem->pKey, pCtx, &tInfo, &pItem->pUser);
    IAllocator_415AEB00* pAllocator = pCtx->pAllocator;
    if (pItem->nTextCapacity >= 0)
    {
        char* pOld = pItem->pText;
        sub_0000000140BB4BD0()->Free(pOld);
        pItem->pText = nullptr;
    }
    pAllocator->Free(pItem);
}
