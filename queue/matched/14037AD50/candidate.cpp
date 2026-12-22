#include "D2Assert.h"
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct D2ActiveRoomStrc;
struct D2UnitStrc;
struct Inventory;

struct ItemData_14032B810
{
    unsigned char aUnk00[0x18];
    unsigned int dwFlags;            // 0x18
    unsigned char aUnk1C[0x14];
    int nExpireFrame;                // 0x30
};

// A shared pointer's control block.
class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;             // 0x08
    long volatile nWeaks;            // 0x0C
};

struct Obj_140284F60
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
Obj_140284F60* sub_0000000140284F60();   // 0x0000000140284F60
void sub_0000000140284FD0(Inventory* self);   // 0x0000000140284FD0

// The unit's own inventory.
struct InventoryPtr_14037AD50
{
    Obj_140284F60* pObject;

    void Reset(Obj_140284F60* p)
    {
        Obj_140284F60* pOld = pObject;
        pObject = p;
        if (pOld)
            sub_0000000140284FD0(reinterpret_cast<Inventory*>(pOld));
    }
};

// Another unit's inventory that this one uses instead of its own.
struct InventoryRef_14037AD50
{
    Obj_140284F60* pObject;
    RefCount_0000000140847080* pControl;

    void Reset()
    {
        RefCount_0000000140847080* pOld = pControl;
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
    ItemData_14032B810* pItemData;   // 0x10
    unsigned char aUnk18[0x78];
    InventoryPtr_14037AD50 tInventory;      // 0x90
    InventoryRef_14037AD50 tInventoryRef;   // 0x98
};

struct D2GameStrc
{
    unsigned char aUnk00[0x106];
    unsigned char nItemsTxtVersion;  // 0x106
    unsigned char aUnk107[0x69];
    int frame;                 // 0x170
};

// Which item to make, and where.
struct ItemPlace_14032B810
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
struct InactiveItem_14037AD50
{
    unsigned char aUnk00[8];
    int nExpireFrame;                // 0x08
    unsigned char aUnk0C[4];
    unsigned short nBytes;           // 0x10
    unsigned char aData[1];          // 0x12
};

struct Unit_14027D6D0;
int sub_0000000140279650(unsigned char nTableVersion, const void* pData, unsigned long long nSize, int bSave,
                         ItemPlace_14032B810* pPlace, int nVersion);   // 0x0000000140279650
D2UnitStrc* sub_000000014032B810(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, const void* pData, int nSize, int nError,
                                 const ItemPlace_14032B810* pPlace, int* pBytesUsed, int nVersion);   // 0x000000014032B810
void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);   // 0x000000014027D6D0
void sub_0000000140285CC0(Obj_140284F60* pInventory, D2UnitStrc* pItem);   // 0x0000000140285CC0
void sub_00000001403184B0(unsigned char nVersion, D2UnitStrc* pItem, D2UnitStrc* pUnit, int nUnused);   // 0x00000001403184B0

inline Obj_140284F60* CreateInventory(D2UnitStrc* pUnit)
{
    pUnit->tInventoryRef.Reset();
    pUnit->tInventory.Reset(sub_0000000140284F60());
    Obj_140284F60* pInventory = pUnit->tInventory.pObject;
    pInventory->pOwner = pUnit;
    pInventory->nId = pUnit->id;
    return pInventory;
}
inline void SetExpireFrame(D2UnitStrc* pItem, int nFrame) { pItem->pItemData->nExpireFrame = nFrame; }

// Makes an item, and those in its sockets, again from its packed form when its room wakes up.
// 0x000000014037AD50
D2UnitStrc* sub_000000014037AD50(D2GameStrc* pGame, D2ActiveRoomStrc* pRoom, const InactiveItem_14037AD50* pInactive)
{
    const unsigned char* pData = pInactive->aData;
    int nSize = pInactive->nBytes;
    ItemPlace_14032B810 tPlace;
    int nBytes;
    sub_0000000140279650(pGame->nItemsTxtVersion, pData, nSize, 1, &tPlace, 0x69);
    D2UnitStrc* pItem = sub_000000014032B810(pGame, pRoom, pData, nSize, 0, &tPlace, &nBytes, 0x69);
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
        Obj_140284F60* pInventory = (Obj_140284F60*)sub_000000014027D6D0(reinterpret_cast<Unit_14027D6D0*>(pItem));
        if (!pInventory)
            pInventory = CreateInventory(pItem);
        const int nSocketed = tPlace.nSocketed;
        for (int i = 0; i < nSocketed; ++i)
        {
            sub_0000000140279650(pGame->nItemsTxtVersion, pData, nSize, 1, &tPlace, 0x69);
            D2UnitStrc* pSocketed = sub_000000014032B810(pGame, nullptr, pData, nSize, 0, &tPlace, &nBytes, 0x69);
            D2_ASSERT(pSocketed);
            pData += nBytes;
            nSize -= nBytes;
            sub_0000000140285CC0(pInventory, pSocketed);
            sub_00000001403184B0(pGame->nItemsTxtVersion, pSocketed, pItem, 0);
        }
    }
    return pItem;
}
