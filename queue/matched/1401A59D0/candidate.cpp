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
struct Owner_14023E9D0;
struct Unit;
struct Unit_140236970;

Widget* UI_FindDescendantByName(Widget*, const char*); // 0x1405F7CC0
Type* sub_000000014060BB50(); // 0x000000014060BB50
// iblis: differs this caller compares the returned type with each of the widget's; the void() wrapper only forwards to it
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
void* sub_0000000140236970(Unit_140236970* pUnit);   // 0x0000000140236970
unsigned char sub_00000001401A79E0(Widget*); // 0x00000001401A79E0
// iblis: differs the result is a tab number here (1 to 4 are compared)
int sub_000000014023E8F0(Storage*); // 0x000000014023E8F0
int sub_000000014023E9D0(Owner_14023E9D0* pOwner);   // 0x000000014023E9D0
void sub_000000014060C1B0(Object* pObject, unsigned char nMode);   // 0x000000014060C1B0
void sub_00000001401A7C50(Widget* pPanel, Unit* pUnit);   // 0x00000001401A7C50
extern int g_PlayerIndex;   // 0x0000000141DD2314

inline Widget* CastToggle_1401A59D0(Widget* pWidget)
{
    if (!pWidget)
        return nullptr;
    Type* pExpected = sub_000000014060BB50();
    for (Type* pType = pWidget->type(); pType; pType = pType->parent)
        if (pType == pExpected)
            return pWidget;
    return nullptr;
}

inline bool IsTabEmpty_1401A59D0(Widget* pPanel, void* pInventory)
{
    if (sub_00000001401A79E0(pPanel) == 1 && !sub_000000014023E8F0((Storage*)pInventory))
        return true;
    switch (sub_00000001401A79E0(pPanel))
    {
    case 2:
    case 3:
    case 4:
        return !sub_000000014023E9D0((Owner_14023E9D0*)pInventory);
    }
    return false;
}

// Turns the previous season's toggle off when the selected tab has nothing from that season.
// 0x00000001401A59D0
void sub_00000001401A59D0(Widget* pPanel)
{
    Widget* pToggle = CastToggle_1401A59D0(UI_FindDescendantByName(pPanel, "ShowPreviousLadderSeasonToggle"));
    if (pToggle && pToggle->bOn)
    {
        Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
        void* pInventory = sub_0000000140236970((Unit_140236970*)pPlayer);
        if (IsTabEmpty_1401A59D0(pPanel, pInventory))
        {
            sub_000000014060C1B0((Object*)pToggle, 0);
            sub_00000001401A7C50(pPanel, pPlayer);
        }
    }
}
