struct EnumType_0000000140122310
{
    unsigned char reserved[16];
    EnumType_0000000140122310* pBase;       // 0x10
};
EnumType_0000000140122310* sub_0000000140186C90();   // 0x0000000140186C90

struct Panel_140C55280
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual EnumType_0000000140122310* GetType();   // 0x58

    char unk0x008[0x50];
    Panel_140C55280** ppChildren;           // 0x58
    unsigned long long nChildren;           // 0x60
    char unk0x068[0xB08 - 0x68];
    int nActionId;                          // 0xB08
    int nInstance;                          // 0xB0C

    Panel_140C55280* GetChild(int nIndex) const
    {
        if (nIndex >= 0 && (unsigned int)nIndex < nChildren)
            return ppChildren[nIndex];
        return nullptr;
    }
};

bool sub_0000000140188250(Panel_140C55280* pSlot, int nArg1, int nArg2);   // 0x0000000140188250
struct D2Object140CB0CD0Strc;
void sub_0000000140C53FA0(void* pUnused, D2Object140CB0CD0Strc* pWidget, bool bFlag, int nId, int nInstance);   // 0x0000000140C53FA0

inline Panel_140C55280* CastSlot_140C55280(Panel_140C55280* pWidget)
{
    if (!pWidget)
        return nullptr;
    EnumType_0000000140122310* pExpected = sub_0000000140186C90();
    for (EnumType_0000000140122310* pType = pWidget->GetType(); pType; pType = pType->pBase)
        if (pType == pExpected)
            return pWidget;
    return nullptr;
}

// Refreshes the hotkey label of every slot widget among the panel's children.
// 0x0000000140C55280
void sub_0000000140C55280(void* pUnused, Panel_140C55280* pPanel)
{
    if (!pPanel)
        return;
    for (unsigned int i = 0; i < pPanel->nChildren; ++i)
    {
        if (Panel_140C55280* pSlot = CastSlot_140C55280(pPanel->GetChild(i)))
        {
            const int nInstance = pSlot->nInstance;
            const int nActionId = pSlot->nActionId;
            const bool bFlag = sub_0000000140188250(pSlot, 0, 0);
sub_0000000140C53FA0(nullptr, (D2Object140CB0CD0Strc*)pSlot, bFlag, nActionId, nInstance);
        }
    }
}
