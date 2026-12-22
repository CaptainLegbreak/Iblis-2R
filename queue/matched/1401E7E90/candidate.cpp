struct Type
{
    unsigned char reserved[16];
    Type* parent;                           // 0x10
};
struct Widget
{
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual Type* type() = 0;
    unsigned char reserved[0xA80];
    bool bOn;                               // 0xA88
};
struct Object;
struct Storage;
struct Owner_1402859A0;
struct Unit;
struct Unit_14027D6D0;

Widget* UI_FindDescendantByName(Widget*, const char*); // 0x140667600
Type* sub_000000014067B4F0(); // 0x000000014067B4F0
// iblis: differs this caller compares the returned type with each of the widget's; the void() wrapper only forwards to it
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);   // 0x000000014027D6D0
unsigned char sub_00000001401EA0F0(Widget*); // 0x00000001401EA0F0
// iblis: differs the result is a tab number here (1 to 4 are compared)
int sub_00000001402858E0(Storage*); // 0x00000001402858E0
int sub_00000001402859A0(Owner_1402859A0* pOwner);   // 0x00000001402859A0
void sub_000000014067BB50(Object* pObject, unsigned char nMode);   // 0x000000014067BB50
void sub_00000001401EA160(Widget* pPanel, Unit* pUnit);   // 0x00000001401EA160
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

inline Widget* CastToggle_1401E7E90(Widget* pWidget)
{
    if (!pWidget)
        return nullptr;
    Type* pExpected = sub_000000014067B4F0();
    for (Type* pType = pWidget->type(); pType; pType = pType->parent)
        if (pType == pExpected)
            return pWidget;
    return nullptr;
}

inline bool IsTabEmpty_1401E7E90(Widget* pPanel, void* pInventory)
{
    if (sub_00000001401EA0F0(pPanel) == 1 && !sub_00000001402858E0((Storage*)pInventory))
        return true;
    switch (sub_00000001401EA0F0(pPanel))
    {
    case 2:
    case 3:
    case 4:
        return !sub_00000001402859A0((Owner_1402859A0*)pInventory);
    }
    return false;
}

// Turns the previous season's toggle off when the selected tab has nothing from that season.
// 0x00000001401E7E90
void sub_00000001401E7E90(Widget* pPanel)
{
    Widget* pToggle = CastToggle_1401E7E90(UI_FindDescendantByName(pPanel, "ShowPreviousLadderSeasonToggle"));
    if (pToggle && pToggle->bOn)
    {
        Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
        void* pInventory = sub_000000014027D6D0((Unit_14027D6D0*)pPlayer);
        if (IsTabEmpty_1401E7E90(pPanel, pInventory))
        {
            sub_000000014067BB50((Object*)pToggle, 0);
            sub_00000001401EA160(pPanel, pPlayer);
        }
    }
}
