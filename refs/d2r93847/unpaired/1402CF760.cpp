// 0x00000001402CF760  D2Client\src\UI\Widgets\AdvancedStashSlotWidget.cpp
// D2R-only (advanced stash): a click on a stash slot. With an item on the cursor (0x14015F100) it is dropped into
// the local player's stash (0x140159A30) unless 0x14015F540 refuses the stash's unit id, refreshing when the slot's
// stack (+0x608) holds fewer than 99. With an empty slot nothing happens. Ctrl(+Shift) clicks go to the slot's
// activate handler (virtual +0xD8) with mode 3 or 0, Shift clicks move the slot's items (0x140159B30 mode 3), a plain
// click goes to the default handler (virtual +0xD0); a refused move shows message 3 through 0x1401A0780.
// The stash lookup is the inline helper of the verified siblings 0x1402CF590 and 0x1402CF680.
#include "D2Assert.h"

struct D2UnitStrc;

struct D2WidgetEventStrc
{
    unsigned long long nValue;
};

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
    virtual void OnActivate(D2WidgetEventStrc* pEvent);                    // +0xD0
    virtual void Activate(D2WidgetEventStrc* pEvent, unsigned char nMode);  // +0xD8

    unsigned char pad0008[0x608 - 0x08];
    D2UnitStrc* pList;                                 // +0x608
};

int sub_000000014008B2D0_GetLocalPlayerId();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480_GetPlayer(int nUnitId);   // 0x000000014009A480
bool sub_000000014023B980();   // 0x000000014023B980
D2UnitStrc* sub_000000014046D9C0(D2UnitStrc* pPlayer);   // 0x000000014046D9C0
// iblis: differs the stash is a unit: this function passes it to UNITS_GetUnitId
D2UnitStrc* sub_000000014046DA50(D2UnitStrc* pPlayer);   // 0x000000014046DA50
// iblis: differs the stash is a unit: this function passes it to UNITS_GetUnitId
unsigned char ITEMMODE_GetAdvancedStashStackCount(D2UnitStrc* pItem);   // 0x000000014046D9A0
D2UnitStrc* sub_000000014015F100();   // 0x000000014015F100
// iblis: differs no argument is set up (rcx is dead after the previous call); returns the cursor item, used as a unit
int sub_000000014120A100_IsKeyDown(int nVirtKey);   // 0x000000014120A100
bool sub_000000014023BAC0();   // 0x000000014023BAC0
bool sub_000000014015A2F0(D2UnitStrc* pItem);   // 0x000000014015A2F0
bool sub_000000014023B820();   // 0x000000014023B820
bool sub_000000014015A110(D2UnitStrc* pItem);   // 0x000000014015A110
void sub_0000000140159B30(D2UnitStrc* pList, D2UnitStrc* pStash, unsigned char nMode);   // 0x0000000140159B30
// iblis: differs mode is a byte (mov r8b,3) as in the verified 0x1402CF680; the stash is a unit
int sub_00000001401C3420(D2UnitStrc* pList);   // 0x00000001401C3420
// iblis: differs takes the slot item (+0x608, an item unit per ITEMMODE_GetAdvancedStashStackCount) or the cursor item
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
bool sub_000000014015F540(int nUnitId);   // 0x000000014015F540
void sub_0000000140159A30(D2UnitStrc* pItem, D2UnitStrc* pStash);   // 0x0000000140159A30
void sub_00000001401A0780(int nValue, int a2, int a3, int a4, bool a5);   // 0x00000001401A0780

inline D2UnitStrc* ADVANCEDSTASH_GetLocalPlayerStash()
{
    D2UnitStrc* pPlayer = sub_000000014009A480_GetPlayer(sub_000000014008B2D0_GetLocalPlayerId());
#line 135 "D2Client\\src\\UI\\Widgets\\AdvancedStashSlotWidget.cpp"
    D2_VERIFY(pPlayer, nullptr);
    return sub_000000014023B980() ? sub_000000014046D9C0(pPlayer) : sub_000000014046DA50(pPlayer);
}

inline void ADVANCEDSTASH_MoveSlotItems(AdvancedStashSlotWidget* pWidget)
{
    D2UnitStrc* pList = pWidget->pList;
    D2UnitStrc* pStash = ADVANCEDSTASH_GetLocalPlayerStash();

    if (!ITEMMODE_GetAdvancedStashStackCount(pList))
    {
        return;
    }

    sub_0000000140159B30(pList, pStash, 3);
    sub_00000001401A0780(sub_00000001401C3420(pList), 0, 0, 0, false);
}

// 0x00000001402CF760
void sub_00000001402CF760_OnClick(AdvancedStashSlotWidget* pWidget, D2WidgetEventStrc tEvent)
{
    D2UnitStrc* pStash = ADVANCEDSTASH_GetLocalPlayerStash();
    D2UnitStrc* pList = pWidget->pList;
    const unsigned char nCount = ITEMMODE_GetAdvancedStashStackCount(pList);

    D2UnitStrc* pCursorItem = sub_000000014015F100();
    if (!pCursorItem)
    {
        if (!nCount)
        {
            return;
        }

        if (sub_000000014120A100_IsKeyDown(0x11))
        {
            if (sub_000000014120A100_IsKeyDown(0x10) && sub_000000014023BAC0())
            {
                pWidget->Activate(&tEvent, 3);
                return;
            }

            if (sub_000000014015A2F0(pList))
            {
                pWidget->Activate(&tEvent, 0);
                return;
            }
        }
        else if (sub_000000014120A100_IsKeyDown(0x10))
        {
            if (sub_000000014023B820() && sub_000000014015A110(pList))
            {
                ADVANCEDSTASH_MoveSlotItems(pWidget);
                return;
            }
        }
        else
        {
            pWidget->OnActivate(&tEvent);
            return;
        }

        sub_00000001401A0780(3, 0, 0, 0, false);
    }
    else
    {
#line 311 "D2Client\\src\\UI\\Widgets\\AdvancedStashSlotWidget.cpp"
        if (!sub_000000014015F540(UNITS_GetUnitId(pStash, __FILE__, __LINE__)))
        {
            sub_0000000140159A30(pCursorItem, pStash);
            if (nCount < 99)
            {
                sub_00000001401A0780(sub_00000001401C3420(pCursorItem), 0, 0, 0, false);
            }
        }
    }
}
