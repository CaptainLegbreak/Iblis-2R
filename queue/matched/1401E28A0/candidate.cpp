struct Unit;
Unit* sub_00000001401E2730();   // 0x00000001401E2730

struct Record_1401E28A0
{
    char aUnknown00[0x9C];
    bool bActive;                           // 0x9C
};

struct Panel_1401E28A0
{
    char aUnknown00[0x10];
    Record_1401E28A0* pRecord;              // 0x10
};

struct Owner_1401E28A0
{
    char aUnknown00[0x608];
    Panel_1401E28A0* pPanel;                // 0x608
};
void sub_000000014013ED70(Panel_1401E28A0* pPanel, Unit* pUnit, int nMode);   // 0x000000014013ED70

// Shows the selected unit in the panel while the panel is active.
// 0x00000001401E28A0
void sub_00000001401E28A0(Owner_1401E28A0* pOwner)
{
    Panel_1401E28A0* pPanel = pOwner->pPanel;
    Unit* pUnit = sub_00000001401E2730();
    if (pPanel && pPanel->pRecord->bActive)
        sub_000000014013ED70(pPanel, pUnit, 0);
}
