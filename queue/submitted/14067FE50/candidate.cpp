struct Owner_67FF80;
void sub_000000014067FF80(Owner_67FF80* owner);   // 0x000000014067FF80
struct Owner_6B2930;
void sub_00000001406B2930(Owner_6B2930* owner);   // 0x00000001406B2930

struct Button_14067FE50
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
    virtual void SetVisible(bool bVisible);   // +0x48
    virtual void SetEnabled(bool bEnabled);   // +0x50
    char aPad08[0x572];
    bool bDirty;                            // 0x57A
};

struct Control;
void sub_000000014066E050(Control* pControl);   // 0x000000014066E050

struct List_14067FE50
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
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Refresh();   // +0xB8
};

inline void Invalidate_14067FE50(Button_14067FE50* pButton)
{
    pButton->bDirty = true;
    sub_000000014066E050(reinterpret_cast<Control*>(pButton));
}

struct Panel_14067FE50
{
    char aPad000[0x558];
    bool bActive;                           // 0x558
    bool bHasButtons;                       // 0x559
    char aPad55A[0x5CC - 0x55A];
    int nSelection;                         // 0x5CC
    char aPad5D0[0x658 - 0x5D0];
    Button_14067FE50* pPrevious;            // 0x658
    Button_14067FE50* pNext;                // 0x660
    char aPad668[0x690 - 0x668];
    List_14067FE50* pList;                  // 0x690
};

struct Owner_14067FE50
{
    char aPad000[0xC0];
    Panel_14067FE50* pPanel;                // 0x0C0
    char aPad0C8[0x140 - 0xC8];
    Button_14067FE50* pButton;              // 0x140
};

// Closes the owner's panel: refreshes the owner, hides its button, finds the panel if it has none yet, resets the
// selection and the list, marks both paging buttons dirty, and disables them when the panel has them.
// 0x000000014067FE50
void sub_000000014067FE50(Owner_14067FE50* pOwner)
{
    sub_000000014067FF80(reinterpret_cast<Owner_67FF80*>(pOwner));
    pOwner->pButton->SetVisible(false);
    Panel_14067FE50* pPanel = pOwner->pPanel;
    if (!pPanel)
    {
        sub_00000001406B2930(reinterpret_cast<Owner_6B2930*>(pOwner));
        pPanel = pOwner->pPanel;
    }
    pPanel->nSelection = 0;
    pPanel->pList->Refresh();
    Invalidate_14067FE50(pPanel->pPrevious);
    Invalidate_14067FE50(pPanel->pNext);
    bool bHasButtons = pPanel->bHasButtons;
    pPanel->bActive = false;
    if (bHasButtons)
    {
        pPanel->pPrevious->SetEnabled(false);
        pPanel->pNext->SetEnabled(false);
    }
}
