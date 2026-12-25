#include <string.h>
#include "D2Assert.h"
struct Unit;
struct ItemData_1400E3170
{
    char pad00[0xA0];
    char tExtra[0x10];                      // 0xA0
};
struct Unit
{
    int nType;                              // 0x00
    char pad04[0x0C];
    ItemData_1400E3170* pItemData;          // 0x10
};
struct D2UnitStrc;
struct Inventory
{
    unsigned int signature;                 // 0x00
    char pad04[0x40 - 0x04];
    Unit* cursor;                           // 0x40
};
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
void sub_000000014014ED20(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x000000014014ED20
// iblis: differs this unit declares it on its own view of the same types
void sub_00000001400909B0(int nPanel, int nMode);   // 0x00000001400909B0
void sub_0000000140165340();   // 0x0000000140165340
void sub_00000001401652E0();   // 0x00000001401652E0
void sub_000000014014DB10(int nNpcId);   // 0x000000014014DB10
Unit* sub_000000014006B290(unsigned int nPlace);   // 0x000000014006B290
void* sub_0000000140236970(Unit* pUnit);   // 0x0000000140236970
int INVENTORY_RemoveItem(D2UnitStrc* pItem);   // 0x000000014023DD50
void SOUNDINST_PlaySound(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern int g_0000000141DEBE60;   // 0x0000000141DEBE60
extern int g_0000000141DEBE64;   // 0x0000000141DEBE64
extern int g_0000000141DEBE68;   // 0x0000000141DEBE68
extern void* g_0000000141DEBE70;   // 0x0000000141DEBE70
extern void* g_0000000141DEBE58;   // 0x0000000141DEBE58
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
extern int g_0000000141DEBC34;   // 0x0000000141DEBC34
extern int g_0000000141DEBCEC;   // 0x0000000141DEBCEC

#pragma pack(push, 1)
struct Packet_1400E3170
{
    unsigned char nId;                      // 0x00
    int nValue;                             // 0x01
    unsigned char nEvent;                   // 0x05
    unsigned char bResult;                  // 0x06
};
#pragma pack(pop)

static __forceinline void FreeText(void*)
{
    sub_0000000140B3AC60()->Free(g_0000000141DEBE58);
    g_0000000141DEBE58 = nullptr;
    unsigned long long nValue = 0;
    sub_000000014014ED20(g_0000000141E076B0, nullptr, &nValue);
}
static __forceinline void* ITEMS_GetExtraData(Unit* pItem)
{
    if (pItem && pItem->nType == 4 && pItem->pItemData)
        return &pItem->pItemData->tExtra;
    return nullptr;
}
static __forceinline void INVENTORY_ClearCursorItem(Inventory* pInventory)
{
    if (!pInventory || pInventory->signature != 0x1020304)
        return;
    Unit* const pItem = pInventory->cursor;
    if (ITEMS_GetExtraData(pItem))
        INVENTORY_RemoveItem((D2UnitStrc*)pItem);
}
static __forceinline void NPC_CloseService()
{
    g_0000000141DEBC34 = 0;
    sub_000000014014DB10(g_0000000141DEBCEC);
    sub_00000001400909B0(8, 0);
}

// The answer of the person who works on an item: opens the panel, or ends the work with its sound.
static __forceinline void IMBUE_HandlePacket(const Packet_1400E3170* pPacket)
{
    switch (pPacket->nEvent)
    {
    case 0:
        g_0000000141DEBE60 = 0;
        g_0000000141DEBE68 = pPacket->nValue;
        sub_0000000140165340();
        break;
    case 1:
        sub_00000001401652E0();
        break;
    case 4:
        g_0000000141DEBE64 = 2;
        if (g_0000000141DEBE70)
        {
            FreeText(g_0000000141DEBE70);
            g_0000000141DEBE70 = nullptr;
        }
        break;
    case 5:
        INVENTORY_ClearCursorItem((Inventory*)sub_0000000140236970(sub_000000014006B290(g_PlayerIndex)));
        if (pPacket->bResult)
            SOUNDINST_PlaySound(5, nullptr, nullptr, nullptr, false);
        else
            SOUNDINST_PlaySound(3, nullptr, nullptr, nullptr, false);
        sub_00000001401652E0();
        break;
    case 6:
    case 7:
        sub_00000001401652E0();
        NPC_CloseService();
        break;
    default:
        D2_ASSERT(false);
        break;
    }
}

// The packet with the answer of the person who works on an item.
// 0x00000001400E3170
void sub_00000001400E3170(const void* pData)
{
    Packet_1400E3170 tPacket;
    memcpy(&tPacket, pData, sizeof(tPacket));
    IMBUE_HandlePacket(&tPacket);
}
