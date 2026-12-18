// 0x00000001402CF590  D2Client\src\UI\Widgets\AdvancedStashSlotWidget.cpp
// D2R-only (advanced stash). Sibling of 0x1402CF680: modes 0 and 3 call 0x1401599A0 with 1 and 2 and the caller's
// flag; mode 0xFF is not handled here (asserted); then refreshes through 0x1401A0780.
#include "D2Assert.h"

struct D2UnitStrc;
struct AdvancedStashList;
struct AdvancedStash;

class AdvancedStashSlotWidget
{
public:
    virtual void Reserved00();
    virtual void Reserved08();
    virtual void Reserved10();
    virtual void Reserved18();
    virtual void Reserved20();
    virtual void Reserved28();
    virtual void Reserved30();
    virtual void Reserved38();
    virtual void Reserved40();
    virtual void Reserved48();
    virtual void Reserved50();
    virtual void Reserved58();
    virtual void Reserved60();
    virtual void Reserved68();
    virtual void Reserved70();
    virtual void Reserved78();
    virtual void Reserved80();
    virtual void Reserved88();
    virtual void Reserved90();
    virtual void Reserved98();
    virtual void ReservedA0();
    virtual void ReservedA8();
    virtual void ReservedB0();
    virtual void ReservedB8();
    virtual void ReservedC0();
    virtual void ReservedC8();
    virtual void OnActivate(void* pArg);              // +0xD0

    unsigned char pad0008[0x608 - 0x08];
    AdvancedStashList* pList;                          // +0x608
};

int sub_000000014008B2D0_GetLocalPlayerId();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480_GetPlayer(int nUnitId);   // 0x000000014009A480
bool sub_000000014023B980();   // 0x000000014023B980
AdvancedStash* sub_000000014046D9C0(D2UnitStrc* pPlayer);   // 0x000000014046D9C0
AdvancedStash* sub_000000014046DA50(D2UnitStrc* pPlayer);   // 0x000000014046DA50
bool ITEMMODE_GetAdvancedStashStackCount(AdvancedStashList* pList);   // 0x000000014046D9A0
void sub_00000001401599A0(AdvancedStashList* pList, AdvancedStash* pStash, unsigned char nMode, bool bFlag);   // 0x00000001401599A0
int sub_00000001401C3420(AdvancedStashList* pList);   // 0x00000001401C3420
void sub_00000001401A0780(int nValue, int a2, int a3, int a4, bool a5);   // 0x00000001401A0780

inline AdvancedStash* ADVANCEDSTASH_GetLocalPlayerStash()
{
    D2UnitStrc* pPlayer = sub_000000014009A480_GetPlayer(sub_000000014008B2D0_GetLocalPlayerId());
#line 135 "D2Client\\src\\UI\\Widgets\\AdvancedStashSlotWidget.cpp"
    D2_VERIFY(pPlayer, nullptr);
    return sub_000000014023B980() ? sub_000000014046D9C0(pPlayer) : sub_000000014046DA50(pPlayer);
}

// 0x00000001402CF590
void sub_00000001402CF590_Activate(AdvancedStashSlotWidget* pWidget, void* pArg, unsigned char nMode, bool bFlag)
{
    AdvancedStashList* pList = pWidget->pList;
    AdvancedStash* pStash = ADVANCEDSTASH_GetLocalPlayerStash();

    if (!ITEMMODE_GetAdvancedStashStackCount(pList))
    {
        return;
    }

    switch (nMode)
    {
    case 0:
        sub_00000001401599A0(pList, pStash, 1, bFlag);
        break;
    case 3:
        sub_00000001401599A0(pList, pStash, 2, bFlag);
        break;
    case 0xFF:
#line 246 "D2Client\\src\\UI\\Widgets\\AdvancedStashSlotWidget.cpp"
        D2_ASSERT(false);
        break;
    }

    sub_00000001401A0780(sub_00000001401C3420(pList), 0, 0, 0, false);
}
