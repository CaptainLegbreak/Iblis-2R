// 0x0000000140232730  Chronicle item preview
// D2R-only (Chronicle): builds a client-side item for a Chronicle entry's tooltip and returns it owned by a
// unique pointer whose deleter is a bc::function (package_cache\bc\0.13.9\include\bc\function.h; an empty callable,
// vtable 0x141CE3E10, stored inline). A class id of -1 gives an empty pointer. The item gets its quality, class, row,
// identified flag (bIdentified) and flag 0x80000000, the value 0x14036DAB0 sets, and, when asked, the local player's
// base properties (ITEMMODS_ApplyBaseProperties).

typedef unsigned long long size_t;

struct D2UnitStrc;
struct D2GameStrc;
struct D2ItemModContextStrc;

struct D2ItemDataStrc
{
    int dwQualityNo;                                 // +0x00
    char _unk0x04[0x3C];
    unsigned short wItemFormat;                      // +0x40
};

struct D2UnitStrc
{
    int dwUnitType;                                  // +0x00
    int dwClassId;                                   // +0x04
    int dwUnitId;                                    // +0x08
    int dwAnimMode;                                  // +0x0C
    D2ItemDataStrc* pItemData;                       // +0x10
};

struct D2ClientGlobalsStrc
{
    char _unk0x00[0x9CF];
    unsigned char nDataFlag;                         // +0x9CF
};

typedef void (*STATLISTCALLBACK)(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, int, int, int);

D2ClientGlobalsStrc* sub_0000000140076010_GetClientGlobals();   // 0x0000000140076010
D2UnitStrc* sub_000000014034BF90(unsigned char nDataFlag, int nUnitType);   // 0x000000014034BF90
void sub_000000014036D380(D2UnitStrc* pItem);   // 0x000000014036D380
void sub_000000014034BC40(D2UnitStrc* pItem);   // 0x000000014034BC40
void STATLIST_AllocStatListEx(D2UnitStrc* pUnit, unsigned char nFlags, STATLISTCALLBACK pfCallback, D2GameStrc* pGame);   // 0x00000001402F65D0
bool sub_000000014008D3B0();   // 0x000000014008D3B0
void ITEMS_SetItemRow(D2UnitStrc* pItem, int nRow);   // 0x000000014036DC80
void ITEMS_SetItemFlag(D2UnitStrc* pItem, unsigned int dwFlag, int bSet);   // 0x000000014036D8F0
void sub_000000014036DAB0(D2UnitStrc* pItem, int nValue);   // 0x000000014036DAB0
int sub_000000014008B2D0();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480(int nPlayerId);   // 0x000000014009A480
void ITEMMODS_ApplyBaseProperties(D2ItemModContextStrc* pContext, D2UnitStrc* pItem);   // 0x00000001403D3310

struct DamageAllocator;

struct DamageAllocatorVTable
{
    void (*pReserved0)();
    void* (*pfAlloc)(DamageAllocator* pAllocator, size_t nSize, size_t nAlign);   // +0x08
    void (*pReserved10[2])();
    void (*pfFree)(DamageAllocator* pAllocator, void* pBlock);   // +0x20
};

struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

struct FunctionImpl
{
    virtual void Destroy(int bFree);
};

struct ChronicleFunctionStorage
{
    union
    {
        size_t nTaggedPointer;                       // +0x00
        struct
        {
            unsigned char bHeap : 1;                 // +0x00, bit 0
        };
    };
    size_t aStorage[4];                              // +0x08

    ChronicleFunctionStorage()
    {
        aStorage[0] = 0;
        aStorage[1] = 0;
        aStorage[2] = 0;
        aStorage[3] = 0;
        nTaggedPointer = 1;
    }

    template <typename F>
    ChronicleFunctionStorage(F tCallable);

    ChronicleFunctionStorage(ChronicleFunctionStorage&& tOther) : nTaggedPointer(1)
    {
        MoveFrom(tOther);
    }

    __forceinline ~ChronicleFunctionStorage()
    {
        if (FunctionImpl* pImpl = Impl())
        {
            pImpl->Destroy(0);
            if (bHeap)
            {
                DamageAllocator* pAllocator = FOG_GetAllocator();
                void (*pfFree)(DamageAllocator*, void*) = pAllocator->pVTable->pfFree;
                pfFree(pAllocator, Impl());
            }

            nTaggedPointer = 1;
        }
    }

    __forceinline FunctionImpl* Impl()
    {
        if (bHeap)
        {
            return reinterpret_cast<FunctionImpl*>(nTaggedPointer & ~1ull);
        }

        return reinterpret_cast<FunctionImpl*>(this);
    }

    ChronicleFunctionStorage* MoveFrom(ChronicleFunctionStorage& tOther);   // 0x0000000140231370
};

void* sub_0000000140231730_AllocateStorage(ChronicleFunctionStorage* pStorage, size_t nSize, size_t nAlign, bool bAllowInline);   // 0x0000000140231730

struct ChronicleItemDeleterVTable;
extern const ChronicleItemDeleterVTable g_0000000141CE3E10;   // 0x0000000141CE3E10

struct ChronicleItemDeleterImpl
{
    const ChronicleItemDeleterVTable* pVTable;
};

// the deleter: an empty callable (its bc::function vtable is 0x141CE3E10)
struct ChronicleItemDeleter
{
};

template <typename F>
ChronicleFunctionStorage::ChronicleFunctionStorage(F tCallable) : nTaggedPointer(1)
{
    ChronicleItemDeleterImpl* pImpl = static_cast<ChronicleItemDeleterImpl*>(
        sub_0000000140231730_AllocateStorage(this, sizeof(ChronicleItemDeleterImpl), alignof(ChronicleItemDeleterImpl), true));
    pImpl->pVTable = &g_0000000141CE3E10;
}

struct ChronicleItemPtr
{
    ChronicleFunctionStorage tDeleter;               // +0x00
    D2UnitStrc* pItem;                               // +0x28

    ChronicleItemPtr() : pItem(nullptr)
    {
    }

    ChronicleItemPtr(D2UnitStrc* pNewItem, ChronicleFunctionStorage&& tNewDeleter)
        : tDeleter(static_cast<ChronicleFunctionStorage&&>(tNewDeleter)), pItem(pNewItem)
    {
    }

    ChronicleItemPtr(ChronicleItemPtr&& tOther)
        : tDeleter(static_cast<ChronicleFunctionStorage&&>(tOther.tDeleter)), pItem(tOther.Release())
    {
    }

    D2UnitStrc* Release()
    {
        D2UnitStrc* pOld = pItem;
        pItem = nullptr;
        return pOld;
    }
};

// 0x0000000140232730
ChronicleItemPtr sub_0000000140232730(int nQuality, int nClassId, int nRow, bool bIdentified, int nValue, bool bApplyPlayer)
{
    if (nClassId == -1)
    {
        return ChronicleItemPtr();
    }

    D2UnitStrc* pItem = sub_000000014034BF90(sub_0000000140076010_GetClientGlobals()->nDataFlag, 4);
    ChronicleItemPtr tItem(pItem, ChronicleFunctionStorage(ChronicleItemDeleter()));
    sub_000000014036D380(pItem);
    sub_000000014034BC40(pItem);
    STATLIST_AllocStatListEx(pItem, 0, nullptr, nullptr);
    pItem->dwClassId = nClassId;
    pItem->pItemData->dwQualityNo = nQuality;
    pItem->pItemData->wItemFormat = sub_000000014008D3B0() ? 2 : 0x65;
    ITEMS_SetItemRow(pItem, nRow);
    ITEMS_SetItemFlag(pItem, 0x10, bIdentified);
    ITEMS_SetItemFlag(pItem, 0x80000000, 1);
    sub_000000014036DAB0(pItem, nValue);
    if (bApplyPlayer)
    {
        ITEMMODS_ApplyBaseProperties(reinterpret_cast<D2ItemModContextStrc*>(sub_000000014009A480(sub_000000014008B2D0())), pItem);
    }

    return tItem;
}
