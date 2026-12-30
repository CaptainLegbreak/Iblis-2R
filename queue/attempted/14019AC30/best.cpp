template<class T> __forceinline T Hold1(T v) { T r = v; T& q = r; return q; }
template<class T> __forceinline T Hold2(const T& v) { T r = v; const T& q = r; return q; }
template<class T> struct HoldS { T v; };
template<class T> __forceinline T Hold3(T v) { HoldS<T> s; s.v = v; const HoldS<T>& r = s; return r.v; }
template<class T> __forceinline bool Hold4(T v) { bool b = !!v; bool& q = b; return q; }
template<class T> __forceinline int Hold5(T v) { int n = (int)v; int& q = n; return q; }
struct Inventory;
struct ItemLink
{
    Inventory* inventory;                   // 0x00
};
struct ItemData
{
    long long reserved[20];
    ItemLink link;                          // 0xA0
};
struct Unit
{
    int type;                               // 0x00
    int reserved[3];
    ItemData* data;                         // 0x10
};
struct Inventory
{
    unsigned int signature;                 // 0x00
    int reserved[15];
    Unit* cursor;                           // 0x40
};
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern bool g_0000000141DDF016;   // 0x0000000141DDF016
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
void* GetPlayerData(Unit*);   // 0x0000000140236970
int sub_0000000140228CE0(Unit* pItem);   // 0x0000000140228CE0
int sub_00000001400AE610(Unit* p);   // 0x00000001400AE610
void sub_000000014023DD50(Unit*);   // 0x000000014023DD50
int sub_0000000140240480(Inventory* pInventory, Unit* pItem, int nSlot);   // 0x0000000140240480
void UNITS_ChangeAnimMode(Unit*, int);   // 0x0000000140238380
void sub_000000014013F110(Inventory*, Unit*);   // 0x000000014013F110
struct Params_14013F030
{
    int nMode;                              // 0x00
    int nOwner;                             // 0x04
    short nX;                               // 0x08
    short nY;                               // 0x0A
    int nPage;                              // 0x0C
};
void sub_000000014015D510(Unit* pPlayer, Inventory* pInventory, void* pOwner, Params_14013F030 tParams);   // 0x000000014015D510
void sub_000000014013F170(Unit* pUnit, Inventory* pInventory, int nMode);   // 0x000000014013F170
int sub_00000001400AC000(Unit* pTarget);   // 0x00000001400AC000
void sub_00000001400F0180(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180
struct Slot_14019AC30
{
    int nSlot;                              // 0x00
    bool bSet;                              // 0x04

    Slot_14019AC30(const int& n) : nSlot(n), bSet(true) {}
};
void sub_000000014013D890(Unit* pItem, Unit* pPlayer, unsigned char nPage, void* p4, const Slot_14019AC30* pSlot);   // 0x000000014013D890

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
    virtual Unit* GetItemAt(const BeltEvent_14019AC30* pEvent);   // +0xC0
};

inline Inventory* GetInventory(Unit* pPlayer) { return static_cast<Inventory*>(GetPlayerData(pPlayer)); }
inline Unit* GetCursorItem(Inventory* pInventory)
{
    Unit* pCursor = nullptr;
    if (pInventory && pInventory->signature == 0x01020304)
        pCursor = pInventory->cursor;
    return pCursor;
}
inline Unit* GetItemInCursor()
{
    Unit* const pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (!pPlayer)
        return nullptr;
    return GetCursorItem(GetInventory(pPlayer));
}
inline void RemoveFrom(Inventory* pInventory, Unit* pItem)
{
    if (pInventory && pItem->type == 4 && pItem->data)
    {
        ItemLink* const pLink = &pItem->data->link;
        if (pLink && pLink->inventory == pInventory)
            sub_000000014023DD50(pItem);
    }
}
inline void SwapBeltItem(Unit* pSource, Unit* pTarget, int nSlot)
{
    Unit* const pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (pPlayer)
    {
        Inventory* const pInventory = GetInventory(pPlayer);
        RemoveFrom(pInventory, pTarget);
        sub_0000000140240480(pInventory, pSource, nSlot);
        UNITS_ChangeAnimMode(pSource, 2);
        sub_000000014013F110(pInventory, pTarget);
    }
}
inline Params_14013F030 MakeSlot(short nX) { Params_14013F030 t; t.nMode = 2; t.nOwner = 0xFF; t.nX = nX; t.nY = 0; t.nPage = 0; return t; }
inline void InsertBeltItem(Unit* pItem, int nSlot)
{
    Unit* const pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (pPlayer)
    {
        Inventory* const pInventory = GetInventory(pPlayer);
        Params_14013F030 tParams;
        tParams.nMode = 2;
        tParams.nOwner = 0xFF;
        tParams.nX = static_cast<short>(nSlot);
        tParams.nY = 0;
        tParams.nPage = 0;
        sub_000000014015D510(pPlayer, pInventory, pItem, tParams);
        sub_000000014013F170(pItem, pInventory, 2);
    }
}

inline void Pick(Unit* pItem, Unit* pPlayer, const Slot_14019AC30& tSlot) { sub_000000014013D890(pItem, pPlayer, 0xFF, nullptr, &tSlot); }

// Puts the item that the pointer holds into a slot of the belt, in exchange for the one that is there.
// 0x000000014019AC30
void sub_000000014019AC30(BeltWidget_14019AC30* pWidget, const BeltEvent_14019AC30* pEvent)
{
    struct W_pItem_7 { Unit* v; }; W_pItem_7 w_pItem; w_pItem.v = GetItemInCursor(); Unit*& pItem = w_pItem.v;
    if (Hold5(pItem) && sub_0000000140228CE0(pItem))
    {
        if (!sub_00000001400AE610(pItem))
        {
            if (g_0000000141DDF016)
            {
                if (Unit* const pTarget = pWidget->GetItemAt(pEvent))
                    SwapBeltItem(pItem, pTarget, pEvent->nSlot);
                else
                    InsertBeltItem(pItem, pEvent->nSlot);
                sub_00000001400F0180(sub_00000001400AC000(pItem), nullptr, nullptr, nullptr, false);
                return;
            }
            Pick(pItem, sub_000000014006B290(g_PlayerIndex), Slot_14019AC30(pEvent->nSlot));
        }
    }
}
