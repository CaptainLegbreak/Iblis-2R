#include <intrin.h>

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct Obj_140284F60;
struct Inventory;
struct D2StatListStrc;
struct sub_00000001400E7A30_Object;
struct Unit_140213940;
struct Registry_14028B4C0;

struct Record_14025BCE0
{
    char unk0x00[0x147];
    unsigned char hasInventory;            // 0x147
    char unk0x148[0x78];
};
struct ItemData_1400BED40
{
    char unk0x00[0x18];
    unsigned int nItemFlags;                // 0x18
};
struct StaticPath_1400BED40
{
    D2ActiveRoomStrc* pRoom;            // 0x00
    int nTargetX;                           // 0x08
    int nTargetY;                           // 0x0C
    int nPosX;                              // 0x10
    int nPosY;                              // 0x14
    char unk0x18[0x8];
    unsigned char nDirection;               // 0x20
};
struct InventoryView_1400BED40
{
    unsigned int nSignature;                // 0x00
    char unk0x04[0x4];
    D2UnitStrc* pOwner;                           // 0x08
    char unk0x10[0x38];
    int nOwnerId;                           // 0x48
};

Obj_140284F60* sub_0000000140284F60();   // 0x0000000140284F60
void sub_0000000140284FD0(Inventory* self);   // 0x0000000140284FD0

struct InventoryPtr_1400BED40
{
    Obj_140284F60* pObject;                 // 0x00

    __forceinline void Reset(Obj_140284F60* p)
    {
        Obj_140284F60* pOld = pObject;
        pObject = p;
        if (pOld)
            sub_0000000140284FD0(reinterpret_cast<Inventory*>(pOld));
    }
    __forceinline InventoryView_1400BED40* operator->() const { return reinterpret_cast<InventoryView_1400BED40*>(pObject); }
};

#pragma intrinsic(_InterlockedExchangeAdd)

// The control block of a standard shared pointer: a table, then the two counts.
struct RefCount_1400BED40
{
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;
    virtual void* Slot2() = 0;
    virtual void* Slot3() = 0;
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
};
struct WeakPtr_1400BED40
{
    void* pObject;                          // 0x00
    RefCount_1400BED40* pCount;             // 0x08
};

struct D2UnitStrc
{
    int nType;                              // 0x00
    int nClassId;                           // 0x04
    int nId;                                // 0x08
    int mode;                               // 0x0C
    ItemData_1400BED40* pItemData;          // 0x10
    char unk0x18[0x20];
    StaticPath_1400BED40* pStaticPath;      // 0x38
    char unk0x40[0x50];
    InventoryPtr_1400BED40 tInventory;      // 0x90
    WeakPtr_1400BED40 tInventoryRef;              // 0x98
    char unk0xA8[0x7C];
    unsigned int nFlags;                    // 0x124
    char unk0x128[0x95];
    unsigned char nItemsTxtVersion;         // 0x1BD
};

void sub_000000014027E980(D2UnitStrc* pUnit);   // 0x000000014027E980
void sub_00000001402AA350(D2UnitStrc* pUnit);   // 0x00000001402AA350
void sub_000000014027EAC0(D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x000000014027EAC0
void sub_00000001402AA0C0(D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom);   // 0x00000001402AA0C0
void sub_000000014027F030(sub_00000001400E7A30_Object* pUnit);   // 0x000000014027F030
Registry_14028B4C0* sub_000000014028B4C0();   // 0x000000014028B4C0
void sub_00000001400780C0(char* pTarget, const void* pEvent);   // 0x00000001400780C0
void sub_00000001400BEBE0(D2UnitStrc* pItem);   // 0x00000001400BEBE0
void sub_000000014010F530(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x000000014010F530
void sub_00000001402537A0(Unit_140213940* pUnit, void* pUnused, int nCallback, int nArg);   // 0x00000001402537A0
D2StatListStrc* AllocState(unsigned int nFlags, unsigned int nExpire, int nOwnerType, unsigned int nOwnerId);   // 0x0000000140253420
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pD2StatListStrc, int bUpdate);   // 0x0000000140253E30
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
void* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0

struct UnitEvent_1400BED40
{
    D2UnitStrc* pUnit;                            // 0x00
};

__forceinline void UNITS_InitStaticPath(D2UnitStrc* pItem, D2ActiveRoomStrc* pRoom, int nX, int nY)
{
    StaticPath_1400BED40* pPath = pItem->pStaticPath;
    pPath->nTargetX = 16 * (nX - nY);
    pPath->nTargetY = 8 * (nX + nY);
    pPath->nDirection = 0;
    pPath->nPosX = nX;
    pPath->nPosY = nY;
    pPath->pRoom = pRoom;
    sub_000000014027EAC0(pItem, pRoom, nX, nY);
    sub_00000001402AA0C0(pItem, pRoom);
}
__forceinline void UNITS_Announce(D2UnitStrc* pItem)
{
    sub_000000014027F030(reinterpret_cast<sub_00000001400E7A30_Object*>(pItem));
    char* pTarget = reinterpret_cast<char*>(sub_000000014028B4C0()) + 0x148;
    const UnitEvent_1400BED40 tEvent = { pItem };
    sub_00000001400780C0(pTarget, &tEvent);
}
inline int ITEMS_HasInventoryValue(D2UnitStrc* pItem)
{
    Record_14025BCE0* pRecord = sub_000000014025BCE0(pItem->nItemsTxtVersion, pItem->nClassId);
    if (!pRecord)
        return 0;
    return pRecord->hasInventory;
}
inline int ITEMS_HasInventory(D2UnitStrc* pItem) { return ITEMS_HasInventoryValue(pItem); }
inline void ITEMS_SetFlag(D2UnitStrc* pItem, unsigned int nFlag)
{
    if (pItem->nType == 4 && pItem->pItemData)
        pItem->pItemData->nItemFlags |= nFlag;
}
// Gives an item an inventory of its own and lets go of the one it shared.
__forceinline void ITEMS_AllocInventory(D2UnitStrc* pItem)
{
    RefCount_1400BED40* pCount = pItem->tInventoryRef.pCount;
    pItem->tInventoryRef.pObject = nullptr;
    pItem->tInventoryRef.pCount = nullptr;
    if (pCount && _InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
        pCount->Slot3();
    pItem->tInventory.Reset(sub_0000000140284F60());
    InventoryView_1400BED40* pInventory = pItem->tInventory.operator->();
    pInventory->pOwner = pItem;
    pInventory->nOwnerId = pItem->nId;
}

// Puts an item into a mode on the client: on the ground at a place, dropping there, or held by someone.
// 0x00000001400BED40
void sub_00000001400BED40(D2UnitStrc* pItem, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMode, int bNew)
{
    if (nMode >= 7)
        return;
    if ((pItem->mode == 3 || pItem->mode == 5) && nMode != 3 && nMode != 5)
        sub_000000014027E980(pItem);
    pItem->mode = nMode;
    sub_00000001402AA350(pItem);
    switch ((unsigned int)pItem->mode)
    {
    case 5:
        UNITS_InitStaticPath(pItem, pRoom, nX, nY);
        pItem->nFlags &= ~2u;
        UNITS_Announce(pItem);
        sub_00000001400BEBE0(pItem);
        break;
    case 3:
        UNITS_InitStaticPath(pItem, pRoom, nX, nY);
        pItem->nFlags |= 2;
        UNITS_Announce(pItem);
        break;
    case 4:
        sub_000000014010F530(0xEB, nullptr, nullptr, nullptr, false);
    case 0:
    case 1:
    case 2:
    case 6:
        pItem->nFlags &= ~2u;
        break;
    default:
        return;
    }
    pItem->nFlags = pItem->nFlags & ~0xCu | 0x20;
    if (!bNew)
        return;
    ITEMS_SetFlag(pItem, 0x10);
    sub_00000001402537A0(reinterpret_cast<Unit_140213940*>(pItem), nullptr, 0, 0);
    D2StatListStrc* pD2StatListStrc = AllocState(0x40, 0, 4, pItem->nId);
    Merge(pItem, pD2StatListStrc, 1);
    if (pItem->nType != 4)
        return;
    // Non-original: the way through a vector register (no code comes of it) keeps the flag as a value, as the original does.
    const int bHasInventory = _mm_cvtsi128_si32(_mm_cvtsi32_si128(ITEMS_HasInventory(pItem)));
    if (bHasInventory && !sub_000000014027D6D0(pItem))
        ITEMS_AllocInventory(pItem);
}
