#include "D2Assert.h"
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct D2ActiveRoomStrc;
struct D2UnitStrc;
struct Inventory;

struct ItemData_1402E24B0
{
    unsigned char aUnk00[0x18];
    unsigned int dwFlags;            // 0x18
    unsigned char aUnk1C[0x14];
    int nExpireFrame;                // 0x30
};

// A shared pointer's control block.
class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;             // 0x08
    long volatile nWeaks;            // 0x0C
};

struct Obj_14023DF70
{
    unsigned int dwMagic;            // 0x00
    char unk0x04[4];
    D2UnitStrc* pOwner;              // 0x08
    char unk0x10[0x18];
    void* p28;                       // 0x28
    void* p30;                       // 0x30
    char unk0x38[0x10];
    int nId;                         // 0x48
    char unk0x4C[0x34];
};
Obj_14023DF70* sub_000000014023DF70();   // 0x000000014023DF70
void sub_000000014023DFE0(Inventory* self);   // 0x000000014023DFE0

// The unit's own inventory.
struct InventoryPtr_14032F660
{
    Obj_14023DF70* pObject;

    void Reset(Obj_14023DF70* p)
    {
        Obj_14023DF70* pOld = pObject;
        pObject = p;
        if (pOld)
            sub_000000014023DFE0(reinterpret_cast<Inventory*>(pOld));
    }
};

// Another unit's inventory that this one uses instead of its own.
struct InventoryRef_14032F660
{
    Obj_14023DF70* pObject;
    RefCount_00000001407D5F40* pControl;

    void Reset()
    {
        RefCount_00000001407D5F40* pOld = pControl;
        pObject = nullptr;
        pControl = nullptr;
        if (pOld && _InterlockedExchangeAdd(&pOld->nWeaks, -1) == 1)
            pOld->DeleteThis();
    }
};

struct D2UnitStrc
{
    int dwUnitType;                  // 0x00
    int dwClassId;                   // 0x04
    int id;                          // 0x08
    int dwMode;                      // 0x0C
    ItemData_1402E24B0* pItemData;   // 0x10
    unsigned char aUnk18[0x78];
    InventoryPtr_14032F660 tInventory;      // 0x90
    InventoryRef_14032F660 tInventoryRef;   // 0x98
};

struct D2GameStrc
{
    unsigned char aUnk00[0x106];
    unsigned char nItemsTxtVersion;  // 0x106
    unsigned char aUnk107[0x69];
    int frame;                 // 0x170
};

// Which item to make, and where.
struct ItemPlace_1402E24B0
{
    int nClassId;                    // 0x00
    unsigned short nX;               // 0x04
    unsigned short nY;               // 0x06
    unsigned char nMode;             // 0x08
    int nUnk0C;                      // 0x0C
    int nUnk10;                      // 0x10
    int nSocketed;                   // 0x14
    void* pUnk18;                    // 0x18
};

// An inactive item: what is left of it while its room is asleep.
struct InactiveItem_14032F660
{
    unsigned char aUnk00[8];
    int nExpireFrame;                // 0x08
    unsigned char aUnk0C[4];
    unsigned short nBytes;           // 0x10
    unsigned char aData[1];          // 0x12
};

struct Unit_140236970;
int sub_00000001402328B0(unsigned char nTableVersion, const void* pData, unsigned long long nSize, int bSave,
                         ItemPlace_1402E24B0* pPlace, int nVersion);   // 0x00000001402328B0
D2UnitStrc* sub_00000001402E24B0(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, const void* pData, int nSize, int nError,
                                 const ItemPlace_1402E24B0* pPlace, int* pBytesUsed, int nVersion);   // 0x00000001402E24B0
void* sub_0000000140236970(Unit_140236970* pUnit);   // 0x0000000140236970
void sub_000000014023ED00(Obj_14023DF70* pInventory, D2UnitStrc* pItem);   // 0x000000014023ED00
void sub_00000001402CF510(unsigned char nVersion, D2UnitStrc* pItem, D2UnitStrc* pUnit, int nUnused);   // 0x00000001402CF510

inline Obj_14023DF70* CreateInventory(D2UnitStrc* pUnit)
{
    pUnit->tInventoryRef.Reset();
    pUnit->tInventory.Reset(sub_000000014023DF70());
    Obj_14023DF70* pInventory = pUnit->tInventory.pObject;
    pInventory->pOwner = pUnit;
    pInventory->nId = pUnit->id;
    return pInventory;
}
inline void SetExpireFrame(D2UnitStrc* pItem, int nFrame) { pItem->pItemData->nExpireFrame = nFrame; }

// Makes an item, and those in its sockets, again from its packed form when its room wakes up.
// 0x000000014032F660
D2UnitStrc* sub_000000014032F660(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, const InactiveItem_14032F660* pInactive)
{
    const unsigned char* pData = pInactive->aData;
    int nSize = pInactive->nBytes;
    ItemPlace_1402E24B0 tPlace;
    int nBytes;
    sub_00000001402328B0(pGame->nItemsTxtVersion, pData, nSize, 1, &tPlace, 0x69);
    D2UnitStrc* pItem = sub_00000001402E24B0(pGame, pRoom, pData, nSize, 0, &tPlace, &nBytes, 0x69);
    if (!pItem)
        return nullptr;
    pData += nBytes;
    nSize -= nBytes;
    const int nExpireFrame = pInactive->nExpireFrame;
    if (nExpireFrame && nExpireFrame < pGame->frame + 15000)
        SetExpireFrame(pItem, pGame->frame + 15000);
    else
        SetExpireFrame(pItem, nExpireFrame);
    if (tPlace.nSocketed)
    {
        Obj_14023DF70* pInventory = (Obj_14023DF70*)sub_0000000140236970(reinterpret_cast<Unit_140236970*>(pItem));
        if (!pInventory)
            pInventory = CreateInventory(pItem);
        const int nSocketed = tPlace.nSocketed;
        for (int i = 0; i < nSocketed; ++i)
        {
            sub_00000001402328B0(pGame->nItemsTxtVersion, pData, nSize, 1, &tPlace, 0x69);
            D2UnitStrc* pSocketed = sub_00000001402E24B0(pGame, nullptr, pData, nSize, 0, &tPlace, &nBytes, 0x69);
            D2_ASSERT(pSocketed);
            pData += nBytes;
            nSize -= nBytes;
            sub_000000014023ED00(pInventory, pSocketed);
            sub_00000001402CF510(pGame->nItemsTxtVersion, pSocketed, pItem, 0);
        }
    }
    return pItem;
}
