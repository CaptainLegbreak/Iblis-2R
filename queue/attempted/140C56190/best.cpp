struct Widget;
struct Timer_14060AEF0;
Widget* sub_00000001401A0FC0();   // 0x00000001401A0FC0
void sub_000000014060AEF0(Timer_14060AEF0* pTimer);   // 0x000000014060AEF0

struct SelectionWidget_1405EDCB0;
struct Registry;
void sub_00000001405EDCB0(Registry* p, SelectionWidget_1405EDCB0* active, SelectionWidget_1405EDCB0* related);   // 0x00000001405EDCB0

struct List_140C56190;

struct Owner_140C56190
{
    char a000[0x180];
    char tRegistry[0x10];               // 0x180
    List_140C56190* pFocused;           // 0x190
    SelectionWidget_1405EDCB0* pLast;   // 0x198
};

struct UI_140C56190
{
    char pad[0xD0];
    Owner_140C56190* pOwner;            // 0xD0
};
extern UI_140C56190* g_0000000141E076A8;   // 0x0000000141E076A8

struct Related_140C56190
{
    char a000[0x160];
    List_140C56190* pList;              // 0x160
};

// A list control: selecting a row asks the control first, then records the row and updates the selection group.
struct List_140C56190
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void OnSelectionChanged();          // 0x68
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual bool CanSelect(int nRow);           // 0x88

    char a008[0x53C];
    int nSelected;                      // 0x544
    int nSelectedSub;                   // 0x548
    char a54C[4];
    Related_140C56190* pRelated;        // 0x550
    char a558[0x320];
    int nRows;                          // 0x878

    bool Select(int nRow);
};

// Selects a row (clamped to the rows there are) if the control allows it; returns whether it did.
// 0x0000000140C56190
bool List_140C56190::Select(int nRow)
{
    const int nLast = nRows - 1;
    if (nRow < 0)
        nRow = 0;
    else if (nLast < nRow)
        nRow = nLast;
    const bool bSelected = CanSelect(nRow);
    if (!bSelected)
        return false;
    if (nSelected != nRow || nSelectedSub != 0)
    {
        nSelected = nRow;
        nSelectedSub = 0;
        if (g_0000000141E076A8->pOwner->pFocused == this)
        {
            OnSelectionChanged();
            Widget* pWidget = sub_00000001401A0FC0();
            if (pWidget)
                sub_000000014060AEF0(reinterpret_cast<Timer_14060AEF0*>(pWidget));
        }
    }
    Owner_140C56190* pOwner = g_0000000141E076A8->pOwner;
    Related_140C56190* pRelated = this->pRelated;
    if (pRelated)
        pRelated->pList = this;
    sub_00000001405EDCB0(reinterpret_cast<Registry*>(pOwner->tRegistry), reinterpret_cast<SelectionWidget_1405EDCB0*>(pRelated),
                         reinterpret_cast<SelectionWidget_1405EDCB0*>(this));
    pOwner->pLast = reinterpret_cast<SelectionWidget_1405EDCB0*>(pRelated);
    return bSelected;
}
