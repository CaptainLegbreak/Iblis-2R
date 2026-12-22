struct Widget;
struct Timer_14067A890;
Widget* sub_00000001401E3850();   // 0x00000001401E3850
void sub_000000014067A890(Timer_14067A890* pTimer);   // 0x000000014067A890

struct SelectionWidget_14065D670;
struct Registry;
void sub_000000014065D670(Registry* p, SelectionWidget_14065D670* active, SelectionWidget_14065D670* related);   // 0x000000014065D670

struct List_140CD1210;

struct Owner_140CD1210
{
    char a000[0x180];
    char tRegistry[0x10];               // 0x180
    List_140CD1210* pFocused;           // 0x190
    SelectionWidget_14065D670* pLast;   // 0x198
};

struct UI_140CD1210
{
    char pad[0xD0];
    Owner_140CD1210* pOwner;            // 0xD0
};
extern UI_140CD1210* g_0000000141EF6910;   // 0x0000000141EF6910

struct Related_140CD1210
{
    char a000[0x160];
    List_140CD1210* pList;              // 0x160
};

// A list control: selecting a row asks the control first, then records the row and updates the selection group.
struct List_140CD1210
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
    Related_140CD1210* pRelated;        // 0x550
    char a558[0x320];
    int nRows;                          // 0x878

    bool Select(int nRow);
};

// Selects a row (clamped to the rows there are) if the control allows it; returns whether it did.
// 0x0000000140CD1210
bool List_140CD1210::Select(int nRow)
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
        if (g_0000000141EF6910->pOwner->pFocused == this)
        {
            OnSelectionChanged();
            Widget* pWidget = sub_00000001401E3850();
            if (pWidget)
                sub_000000014067A890(reinterpret_cast<Timer_14067A890*>(pWidget));
        }
    }
    Owner_140CD1210* pOwner = g_0000000141EF6910->pOwner;
    Related_140CD1210* pRelated = this->pRelated;
    if (pRelated)
        pRelated->pList = this;
    sub_000000014065D670(reinterpret_cast<Registry*>(pOwner->tRegistry), reinterpret_cast<SelectionWidget_14065D670*>(pRelated),
                         reinterpret_cast<SelectionWidget_14065D670*>(this));
    pOwner->pLast = reinterpret_cast<SelectionWidget_14065D670*>(pRelated);
    return bSelected;
}
