#include <intrin.h>

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct Obj_14023DF70;
struct Inventory;
struct D2StatListStrc;
struct sub_00000001400D03A0_Object;
struct Unit_140213940;
struct Registry_140244490;

struct Record_140214DE0
{
    char unk0x00[0x147];
    unsigned char hasInventory;            // 0x147
    char unk0x148[0x78];
};
struct ItemData_1400A7B50
{
    char unk0x00[0x18];
    unsigned int nItemFlags;                // 0x18
};
struct StaticPath_1400A7B50
{
    D2ActiveRoomStrc* pRoom;            // 0x00
    int nTargetX;                           // 0x08
    int nTargetY;                           // 0x0C
    int nPosX;                              // 0x10
    int nPosY;                              // 0x14
    char unk0x18[0x8];
    unsigned char nDirection;               // 0x20
};
struct InventoryView_1400A7B50
{
    unsigned int nSignature;                // 0x00
    char unk0x04[0x4];
    D2UnitStrc* pOwner;                           // 0x08
    char unk0x10[0x38];
    int nOwnerId;                           // 0x48
};

Obj_14023DF70* sub_000000014023DF70();   // 0x000000014023DF70
void sub_000000014023DFE0(Inventory* self);   // 0x000000014023DFE0

struct InventoryPtr_1400A7B50
{
    Obj_14023DF70* pObject;                 // 0x00

    __forceinline void Reset(Obj_14023DF70* p)
    {
        Obj_14023DF70* pOld = pObject;
        pObject = p;
        if (pOld)
            sub_000000014023DFE0(reinterpret_cast<Inventory*>(pOld));
    }
    __forceinline InventoryView_1400A7B50* operator->() const { return reinterpret_cast<InventoryView_1400A7B50*>(pObject); }
};

#pragma intrinsic(_InterlockedExchangeAdd)

// The control block of a standard shared pointer: a table, then the two counts.
struct RefCount_1400A7B50
{
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;
    virtual void* Slot2() = 0;
    virtual void* Slot3() = 0;
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
};
struct WeakPtr_1400A7B50
{
    void* pObject;                          // 0x00
    RefCount_1400A7B50* pCount;             // 0x08
};

struct D2UnitStrc
{
    int nType;                              // 0x00
    int nClassId;                           // 0x04
    int nId;                                // 0x08
    int mode;                               // 0x0C
    ItemData_1400A7B50* pItemData;          // 0x10
    char unk0x18[0x20];
    StaticPath_1400A7B50* pStaticPath;      // 0x38
    char unk0x40[0x50];
    InventoryPtr_1400A7B50 tInventory;      // 0x90
    WeakPtr_1400A7B50 tInventoryRef;              // 0x98
    char unk0xA8[0x7C];
    unsigned int nFlags;                    // 0x124
    char unk0x128[0x95];
    unsigned char nItemsTxtVersion;         // 0x1BD
};

void sub_0000000140237A30(D2UnitStrc* pUnit);   // 0x0000000140237A30
void sub_00000001402625E0(D2UnitStrc* pUnit);   // 0x00000001402625E0
void sub_0000000140237B70(D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom, int nX, int nY);   // 0x0000000140237B70
void sub_0000000140262350(D2UnitStrc* pUnit, D2ActiveRoomStrc* pRoom);   // 0x0000000140262350
void sub_0000000140238090(sub_00000001400D03A0_Object* pUnit);   // 0x0000000140238090
Registry_140244490* sub_0000000140244490();   // 0x0000000140244490
void sub_000000014006E4A0(char* pTarget, const void* pEvent);   // 0x000000014006E4A0
void sub_00000001400A79F0(D2UnitStrc* pItem);   // 0x00000001400A79F0
void sub_00000001400F0180(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180
void sub_000000014020DA40(Unit_140213940* pUnit, void* pUnused, int nCallback, int nArg);   // 0x000000014020DA40
D2StatListStrc* AllocState(unsigned int nFlags, unsigned int nExpire, int nOwnerType, unsigned int nOwnerId);   // 0x000000014020D7D0
void Merge(D2UnitStrc* pUnit, D2StatListStrc* pD2StatListStrc, int bUpdate);   // 0x000000014020DFF0
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
void* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970

struct UnitEvent_1400A7B50
{
    D2UnitStrc* pUnit;                            // 0x00
};

__forceinline void UNITS_InitStaticPath(D2UnitStrc* pItem, D2ActiveRoomStrc* pRoom, int nX, int nY)
{
    StaticPath_1400A7B50* pPath = pItem->pStaticPath;
    pPath->nTargetX = 16 * (nX - nY);
    pPath->nTargetY = 8 * (nX + nY);
    pPath->nDirection = 0;
    pPath->nPosX = nX;
    pPath->nPosY = nY;
    pPath->pRoom = pRoom;
    sub_0000000140237B70(pItem, pRoom, nX, nY);
    sub_0000000140262350(pItem, pRoom);
}
__forceinline void UNITS_Announce(D2UnitStrc* pItem)
{
    sub_0000000140238090(reinterpret_cast<sub_00000001400D03A0_Object*>(pItem));
    char* pTarget = reinterpret_cast<char*>(sub_0000000140244490()) + 0x148;
    const UnitEvent_1400A7B50 tEvent = { pItem };
    sub_000000014006E4A0(pTarget, &tEvent);
}
inline int ITEMS_HasInventoryValue(D2UnitStrc* pItem)
{
    Record_140214DE0* pRecord = sub_0000000140214DE0(pItem->nItemsTxtVersion, pItem->nClassId);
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
    RefCount_1400A7B50* pCount = pItem->tInventoryRef.pCount;
    pItem->tInventoryRef.pObject = nullptr;
    pItem->tInventoryRef.pCount = nullptr;
    if (pCount && _InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
        pCount->Slot3();
    pItem->tInventory.Reset(sub_000000014023DF70());
    InventoryView_1400A7B50* pInventory = pItem->tInventory.operator->();
    pInventory->pOwner = pItem;
    pInventory->nOwnerId = pItem->nId;
}

// Puts an item into a mode on the client: on the ground at a place, dropping there, or held by someone.
// 0x00000001400A7B50
void sub_00000001400A7B50(D2UnitStrc* pItem, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMode, int bNew)
{
    if (nMode >= 7)
        return;
    if ((pItem->mode == 3 || pItem->mode == 5) && nMode != 3 && nMode != 5)
        sub_0000000140237A30(pItem);
    pItem->mode = nMode;
    sub_00000001402625E0(pItem);
    switch ((unsigned int)pItem->mode)
    {
    case 5:
        UNITS_InitStaticPath(pItem, pRoom, nX, nY);
        pItem->nFlags &= ~2u;
        UNITS_Announce(pItem);
        sub_00000001400A79F0(pItem);
        break;
    case 3:
        UNITS_InitStaticPath(pItem, pRoom, nX, nY);
        pItem->nFlags |= 2;
        UNITS_Announce(pItem);
        break;
    case 4:
        sub_00000001400F0180(0xEB, nullptr, nullptr, nullptr, false);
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
    sub_000000014020DA40(reinterpret_cast<Unit_140213940*>(pItem), nullptr, 0, 0);
    D2StatListStrc* pD2StatListStrc = AllocState(0x40, 0, 4, pItem->nId);
    Merge(pItem, pD2StatListStrc, 1);
    if (pItem->nType != 4)
        return;
    // Non-original: the way through a vector register (no code comes of it) keeps the flag as a value, as the original does.
    const int bHasInventory = _mm_cvtsi128_si32(_mm_cvtsi32_si128(ITEMS_HasInventory(pItem)));
    if (bHasInventory && !sub_0000000140236970(pItem))
        ITEMS_AllocInventory(pItem);
}
