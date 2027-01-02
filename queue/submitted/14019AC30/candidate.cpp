struct D2InventoryStrc;
struct ItemLink
{
    D2InventoryStrc* inventory;                   // 0x00
};
struct ItemData
{
    long long reserved[20];
    ItemLink link;                          // 0xA0
};
struct D2UnitStrc
{
    int type;                               // 0x00
    int reserved[3];
    ItemData* data;                         // 0x10
};
struct D2InventoryStrc
{
    unsigned int dwSignature;                 // 0x00
    int reserved[15];
    D2UnitStrc* pCursorItem;                           // 0x40
};
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern bool g_0000000141DDF016;   // 0x0000000141DDF016
D2UnitStrc* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
void* GetPlayerData(D2UnitStrc*);   // 0x0000000140236970
int sub_0000000140228CE0(D2UnitStrc* pItem);   // 0x0000000140228CE0
int sub_00000001400AE610(D2UnitStrc* p);   // 0x00000001400AE610
int INVENTORY_RemoveItem(D2UnitStrc*);   // 0x000000014023DD50
int sub_0000000140240480(D2InventoryStrc* pInventory, D2UnitStrc* pItem, int nSlot);   // 0x0000000140240480
int UNITS_ChangeAnimMode(void*, int);   // 0x0000000140238380
struct Unit;
struct Inventory;
struct Unit_1400AC000;
void sub_000000014013F110(Inventory*, Unit*);   // 0x000000014013F110
struct Request_14013EF90
{
    int nType;                              // 0x00
    int nFlags;                             // 0x04
    short nId;                              // 0x08
    short nPad;                             // 0x0A
    int nValue;                             // 0x0C
};
void sub_000000014015D510(D2UnitStrc* pPlayer, D2InventoryStrc* pInventory, void* pItem, Request_14013EF90 tParams);   // 0x000000014015D510
// iblis: differs the 16 bytes go by value here (the compiler passes their address, as the other units write it); handing over the address of a local gives 502 bytes
void sub_000000014013F170(Unit* pUnit, Inventory* pInventory, int nMode);   // 0x000000014013F170
int sub_00000001400AC000(Unit_1400AC000* pTarget);   // 0x00000001400AC000
void SOUNDINST_PlaySound(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180
struct Slot_14019AC30
{
    int nSlot;                              // 0x00
    bool bSet;                              // 0x04

    Slot_14019AC30(const int& n) : nSlot(n), bSet(true) {}
};
void sub_000000014013D890(D2UnitStrc* pItem, D2UnitStrc* pPlayer, unsigned char nPage, void* p4, const Slot_14019AC30* pSlot);   // 0x000000014013D890

struct BeltEvent_14019AC30
{
    int nSlot;                              // 0x00
};
struct BeltWidget_14019AC30
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04(); virtual void Slot05();
    virtual void Slot06(); virtual void Slot07(); virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15(); virtual void Slot16(); virtual void Slot17();
    virtual void Slot18(); virtual void Slot19(); virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual D2UnitStrc* GetItemAt(const BeltEvent_14019AC30* pEvent);   // +0xC0
};

inline D2InventoryStrc* GetInventory(D2UnitStrc* pPlayer) { return static_cast<D2InventoryStrc*>(GetPlayerData(pPlayer)); }
inline D2UnitStrc* GetCursorItem(D2InventoryStrc* pInventory)
{
    D2UnitStrc* pCursor = nullptr;
    if (pInventory && pInventory->dwSignature == 0x01020304)
        pCursor = pInventory->pCursorItem;
    return pCursor;
}
inline D2UnitStrc* GetItemInCursor()
{
    D2UnitStrc* const pPlayer = sub_000000014006B290(g_PlayerIndex);
    D2UnitStrc* const pCursor = pPlayer ? GetCursorItem(GetInventory(pPlayer)) : nullptr;
    return pCursor;
}
inline void RemoveFrom(D2InventoryStrc* pInventory, D2UnitStrc* pItem)
{
    if (pInventory && pItem->type == 4 && pItem->data)
    {
        ItemLink* const pLink = &pItem->data->link;
        if (pLink && pLink->inventory == pInventory)
            INVENTORY_RemoveItem(pItem);
    }
}
inline void SwapBeltItem(D2UnitStrc* pSource, D2UnitStrc* pTarget, int nSlot)
{
    D2UnitStrc* const pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (pPlayer)
    {
        D2InventoryStrc* const pInventory = GetInventory(pPlayer);
        RemoveFrom(pInventory, pTarget);
        sub_0000000140240480(pInventory, pSource, nSlot);
        UNITS_ChangeAnimMode(pSource, 2);
        sub_000000014013F110(reinterpret_cast<Inventory*>(pInventory), reinterpret_cast<Unit*>(pTarget));
    }
}
inline void InsertBeltItem(D2UnitStrc* pItem, int nSlot)
{
    D2UnitStrc* const pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (pPlayer)
    {
        D2InventoryStrc* const pInventory = GetInventory(pPlayer);
        Request_14013EF90 tParams;
        tParams.nType = 2;
        tParams.nFlags = 0xFF;
        tParams.nId = static_cast<short>(nSlot);
        tParams.nPad = 0;
        tParams.nValue = 0;
        sub_000000014015D510(pPlayer, pInventory, pItem, tParams);
        sub_000000014013F170(reinterpret_cast<Unit*>(pItem), reinterpret_cast<Inventory*>(pInventory), 2);
    }
}

inline void Pick(D2UnitStrc* pItem, D2UnitStrc* pPlayer, const Slot_14019AC30& tSlot) { sub_000000014013D890(pItem, pPlayer, 0xFF, nullptr, &tSlot); }

// Puts the item that the pointer holds into a slot of the belt, in exchange for the one that is there.
// 0x000000014019AC30
void sub_000000014019AC30(BeltWidget_14019AC30* pWidget, const BeltEvent_14019AC30* pEvent)
{
    D2UnitStrc* const pItem = GetItemInCursor();
    if (pItem && sub_0000000140228CE0(pItem))
    {
        if (!sub_00000001400AE610(pItem))
        {
            if (g_0000000141DDF016)
            {
                if (D2UnitStrc* const pTarget = pWidget->GetItemAt(pEvent))
                    SwapBeltItem(pItem, pTarget, pEvent->nSlot);
                else
                    InsertBeltItem(pItem, pEvent->nSlot);
                SOUNDINST_PlaySound(sub_00000001400AC000(reinterpret_cast<Unit_1400AC000*>(pItem)), nullptr, nullptr, nullptr, false);
                return;
            }
            Pick(pItem, sub_000000014006B290(g_PlayerIndex), Slot_14019AC30(pEvent->nSlot));
        }
    }
}
