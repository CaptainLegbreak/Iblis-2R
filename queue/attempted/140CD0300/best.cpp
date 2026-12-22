struct EnumType_000000014014D5A0
{
    unsigned char reserved[16];
    EnumType_000000014014D5A0* pBase;       // 0x10
};
EnumType_000000014014D5A0* sub_00000001401C90B0();   // 0x00000001401C90B0

struct Panel_140CD0300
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
    virtual EnumType_000000014014D5A0* GetType();   // 0x58

    char unk0x008[0x50];
    Panel_140CD0300** ppChildren;           // 0x58
    unsigned long long nChildren;           // 0x60
    char unk0x068[0xB08 - 0x68];
    int nActionId;                          // 0xB08
    int nInstance;                          // 0xB0C

    Panel_140CD0300* GetChild(int nIndex) const
    {
        if (nIndex >= 0 && (unsigned int)nIndex < nChildren)
            return ppChildren[nIndex];
        return nullptr;
    }
};

bool sub_00000001401CA660(Panel_140CD0300* pSlot, int nArg1, int nArg2);   // 0x00000001401CA660
struct D2Object140D33A80Strc;
void sub_0000000140CCF080(void* pUnused, D2Object140D33A80Strc* pWidget, bool bFlag, int nId, int nInstance);   // 0x0000000140CCF080

inline Panel_140CD0300* CastSlot_140CD0300(Panel_140CD0300* pWidget)
{
    if (!pWidget)
        return nullptr;
    EnumType_000000014014D5A0* pExpected = sub_00000001401C90B0();
    for (EnumType_000000014014D5A0* pType = pWidget->GetType(); pType; pType = pType->pBase)
        if (pType == pExpected)
            return pWidget;
    return nullptr;
}

// Refreshes the hotkey label of every slot widget among the panel's children.
// 0x0000000140CD0300
void sub_0000000140CD0300(void* pUnused, Panel_140CD0300* pPanel)
{
    if (!pPanel)
        return;
    for (unsigned int i = 0; i < pPanel->nChildren; ++i)
    {
        if (Panel_140CD0300* pSlot = CastSlot_140CD0300(pPanel->GetChild(i)))
        {
            const int nInstance = pSlot->nInstance;
            const int nActionId = pSlot->nActionId;
            const bool bFlag = sub_00000001401CA660(pSlot, 0, 0);
sub_0000000140CCF080(nullptr, (D2Object140D33A80Strc*)pSlot, bFlag, nActionId, nInstance);
        }
    }
}
