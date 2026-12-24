// iblis: std:c++17
#include <optional>
struct ItemData
{
    char unk0x00[0x55];
    unsigned char page;                     // 0x55
};
struct Unit
{
    int type;                               // 0x00
    int nId;                                // 0x08
    int nMode;                              // 0x0C
    ItemData* pItemData;                    // 0x10
};
struct Slot_1401B23C0
{
    int nItemId;                            // 0x00
    int unk0x04;
    bool bDisabled;                         // 0x08
    char unk0x09;
    unsigned char nKind;                    // 0x0A
    char unk0x0B[5];
    Slot_1401B23C0* pNext;                  // 0x10
};
struct Inventory_1401B23C0
{
    char unk0x00[0x68];
    Slot_1401B23C0* pFirstSlot;             // 0x68
};
struct Position_1401B23C0
{
    int nX;
    int nY;
};

extern int g_PlayerIndex;   // 0x0000000141DD2314
int sub_00000001400AE610(Unit* p);   // 0x00000001400AE610
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
struct Unit_140236970;
void* sub_0000000140236970(Unit_140236970* pUnit);   // 0x0000000140236970
// the client's units: one hash table of 128 lists for each unit type
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
void sub_000000014013D2A0(Unit* pItem, Unit* pTarget, unsigned char nAction, unsigned char nPage, bool bFlag, const std::optional<Position_1401B23C0>& tPosition);   // 0x000000014013D2A0
// iblis: differs the same parameters, under the types this unit uses
void SOUNDINST_PlaySound(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180

struct Widget_1401B23C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual Unit* GetItem();                // 0xC0
};

inline unsigned char GetPage_1401B23C0(const Unit* pItem)
{
    if (pItem->type == 4 && pItem->pItemData)
        return pItem->pItemData->page;
    return 0xFF;
}

inline void UseOnFirstSlot_1401B23C0(Unit* pItem)
{
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (!pPlayer)
        return;
    Inventory_1401B23C0* pInventory = (Inventory_1401B23C0*)sub_0000000140236970((Unit_140236970*)pPlayer);
    for (Slot_1401B23C0* pSlot = pInventory->pFirstSlot; pSlot; pSlot = pSlot->pNext)
    {
        if (pSlot->nKind == 1 && !pSlot->bDisabled)
        {
            if (Unit* pTarget = CLIENT_FindUnit(pSlot->nItemId, 0))
                sub_000000014013D2A0(pItem, pTarget, 4, GetPage_1401B23C0(pItem), true, std::nullopt);
            return;
        }
    }
}

// Uses the shown item on the player's first active slot and plays the click sound.
// 0x00000001401B23C0
void sub_00000001401B23C0(Widget_1401B23C0* pThis)
{
    Unit* pItem = pThis->GetItem();
    if (pItem && !sub_00000001400AE610(pItem))
        UseOnFirstSlot_1401B23C0(pItem);
    SOUNDINST_PlaySound(3, nullptr, nullptr, nullptr, false);
}
