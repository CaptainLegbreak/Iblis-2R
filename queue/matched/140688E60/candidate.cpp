struct Panel_140688E60
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09();
    virtual void SetActive(bool bActive);           // 0x50
    char pad08[0x572];
    bool bHidden;                                   // 0x57A
};

struct View_140688E60
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot0A(); virtual void Slot0B();
    virtual void Slot0C(); virtual void Slot0D(); virtual void Slot0E(); virtual void Slot0F();
    virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13();
    virtual void Slot14(); virtual void Slot15(); virtual void Slot16();
    virtual void Hide();                            // 0xB8
    virtual void Show();                            // 0xC0
};

struct Owner_140688E60
{
    char pad000[0x558];
    bool bActive;                                   // 0x558
    bool bForward;                                  // 0x559
    char pad55A[0x5CC - 0x55A];
    int n5CC;                                       // 0x5CC
    char pad5D0[0x658 - 0x5D0];
    Panel_140688E60* pFirst;                        // 0x658
    Panel_140688E60* pSecond;                       // 0x660
    char pad668[0x690 - 0x668];
    View_140688E60* pView;                          // 0x690
};

struct Control;
void sub_000000014066E0F0(Control* pControl);   // 0x000000014066E0F0
void sub_000000014066E050(Control* pControl);   // 0x000000014066E050

inline void SetShown_140688E60(Panel_140688E60* pPanel)
{
    pPanel->bHidden = false;
    sub_000000014066E0F0(reinterpret_cast<Control*>(pPanel));
}

inline void SetHidden_140688E60(Panel_140688E60* pPanel)
{
    pPanel->bHidden = true;
    sub_000000014066E050(reinterpret_cast<Control*>(pPanel));
}

// 0x0000000140688E60
void sub_0000000140688E60(Owner_140688E60* pThis, bool bActive)
{
    if (bActive)
    {
        pThis->pView->Show();
        SetShown_140688E60(pThis->pFirst);
        SetShown_140688E60(pThis->pSecond);
    }
    else
    {
        pThis->n5CC = 0;
        pThis->pView->Hide();
        SetHidden_140688E60(pThis->pFirst);
        SetHidden_140688E60(pThis->pSecond);
    }
    pThis->bActive = bActive;
    if (pThis->bForward)
    {
        pThis->pFirst->SetActive(bActive);
        pThis->pSecond->SetActive(bActive);
    }
}
