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
    int nClassId;                           // 0x04
    int nId;                                // 0x08
    int nMode;                              // 0x0C
    ItemData* pItemData;                    // 0x10
};
struct Slot_1401F4BA0
{
    int nItemId;                            // 0x00
    int unk0x04;
    bool bDisabled;                         // 0x08
    char unk0x09;
    unsigned char nKind;                    // 0x0A
    char unk0x0B[5];
    Slot_1401F4BA0* pNext;                  // 0x10
};
struct Inventory_1401F4BA0
{
    char unk0x00[0x68];
    Slot_1401F4BA0* pFirstSlot;             // 0x68
};
struct Position_1401F4BA0
{
    int nX;
    int nY;
};

extern int g_PlayerIndex;   // 0x0000000141EBE5EC
int sub_00000001400C5B40(Unit* p);   // 0x00000001400C5B40
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
struct Unit_14027D6D0;
void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);   // 0x000000014027D6D0
Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
void sub_000000014016B660(Unit* pItem, Unit* pTarget, unsigned char nAction, unsigned char nPage, bool bFlag, const std::optional<Position_1401F4BA0>& tPosition);   // 0x000000014016B660
void sub_000000014010F530(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x000000014010F530

struct Widget_1401F4BA0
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

inline unsigned char GetPage_1401F4BA0(const Unit* pItem)
{
    if (pItem->type == 4 && pItem->pItemData)
        return pItem->pItemData->page;
    return 0xFF;
}

inline void UseOnFirstSlot_1401F4BA0(Unit* pItem)
{
    Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    if (!pPlayer)
        return;
    Inventory_1401F4BA0* pInventory = (Inventory_1401F4BA0*)sub_000000014027D6D0((Unit_14027D6D0*)pPlayer);
    for (Slot_1401F4BA0* pSlot = pInventory->pFirstSlot; pSlot; pSlot = pSlot->pNext)
    {
        if (pSlot->nKind == 1 && !pSlot->bDisabled)
        {
            if (Unit* pTarget = sub_000000014006DD30(pSlot->nItemId, 0))
                sub_000000014016B660(pItem, pTarget, 4, GetPage_1401F4BA0(pItem), true, std::nullopt);
            return;
        }
    }
}

// Uses the shown item on the player's first active slot and plays the click sound.
// 0x00000001401F4BA0
void sub_00000001401F4BA0(Widget_1401F4BA0* pThis)
{
    Unit* pItem = pThis->GetItem();
    if (pItem && !sub_00000001400C5B40(pItem))
        UseOnFirstSlot_1401F4BA0(pItem);
    sub_000000014010F530(3, nullptr, nullptr, nullptr, false);
}
