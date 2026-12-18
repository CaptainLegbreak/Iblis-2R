// 0x00000001402CF4A0  D2Client\src\UI\Widgets\AdvancedStashSlotWidget.cpp
// D2R-only (advanced stash). Whether the item the slot shows (0x14014F1E0) is of the same class as the slot's
// own item (+0x600); an empty slot accepts anything.

struct D2UnitStrc;

struct AdvancedStashSlotWidget
{
    char _unk0x000[0x600];
    D2UnitStrc* pItem;                                 // +0x600
};

D2UnitStrc* sub_000000014014F1E0_GetShownItem(AdvancedStashSlotWidget* pWidget);   // 0x000000014014F1E0
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860

// 0x00000001402CF4A0
bool sub_00000001402CF4A0_IsSameItemClass(AdvancedStashSlotWidget* pWidget)
{
    D2UnitStrc* pShown = sub_000000014014F1E0_GetShownItem(pWidget);
    if (!pShown)
    {
        return true;
    }

#line 449 "D2Client\\src\\UI\\Widgets\\AdvancedStashSlotWidget.cpp"
    if (UNITS_GetUnitClassId(pShown, __FILE__, __LINE__) != UNITS_GetUnitClassId(pWidget->pItem, __FILE__, __LINE__))
    {
        return false;
    }
    return true;
}
