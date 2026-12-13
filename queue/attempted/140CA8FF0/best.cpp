// Finds the "ChronicleTabs" panel and, when it is a panel of the expected widget type, looks for its
// ChroniclePanelMessage/ToggleChildPanel entry whose target resolves to this object's id, and selects that entry.
struct D2Object140D33A80Strc;
struct WidgetType {
    unsigned char reserved[16];
    WidgetType* parent;
};
struct Entry_140CA8FF0
{
    unsigned long long nMessage;
    unsigned long long nAction;                 // 0x08
    void* pTarget;                              // 0x10
    bool bTargetValid;                          // 0x18
};
struct Panel_140CA8FF0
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
    virtual WidgetType* GetType();              // 0x58
    char aUnk008[0x550];
    int nEntries;                               // 0x558
    char aUnk55C[0x5F4];
    Entry_140CA8FF0 aEntries[1];                // 0xB50
};
struct Owner_140CA8FF0
{
    char aUnk000[0x1A8];
    int nId;                                    // 0x1A8
};
struct Name_140CA8FF0
{
    char aData[0x50];
};

void* sub_0000000140667550(D2Object140D33A80Strc* pObject, const char* szName);   // 0x0000000140667550
WidgetType* sub_0000000140668440();   // 0x0000000140668440
unsigned long long sub_00000001400649B0(const char* szName, unsigned long long nSeed);   // 0x00000001400649B0
void* sub_000000014068FFD0(Name_140CA8FF0* pOut, void* pTarget);   // 0x000000014068FFD0
int sub_0000000140CA9E50(Owner_140CA8FF0* pOwner, void* pName);   // 0x0000000140CA9E50
void sub_000000014066A700(Panel_140CA8FF0* pPanel, int nIndex, int nFlags);   // 0x000000014066A700

inline bool IsA_140CA8FF0(WidgetType* pType, WidgetType* pWanted)
{
    for (; pType; pType = pType->parent)
        if (pType == pWanted)
            return true;
    return false;
}

// 0x0000000140CA8FF0
void sub_0000000140CA8FF0(Owner_140CA8FF0* pOwner)
{
    Panel_140CA8FF0* pPanel = static_cast<Panel_140CA8FF0*>(
        sub_0000000140667550(reinterpret_cast<D2Object140D33A80Strc*>(pOwner), "ChronicleTabs"));
    if (!pPanel)
        return;
    WidgetType* pWanted = sub_0000000140668440();
    if (!IsA_140CA8FF0(pPanel->GetType(), pWanted))
        return;
    for (int i = 0; i < pPanel->nEntries; ++i)
    {
        Entry_140CA8FF0* pEntry = &pPanel->aEntries[i];
        if (pEntry->nMessage != sub_00000001400649B0("ChroniclePanelMessage", 0xAF63FE4C86022652ull))
            continue;
        if (pEntry->nAction != sub_00000001400649B0("ToggleChildPanel", 0xAF64094C86023903ull))
            continue;
        Name_140CA8FF0 tName;
        void* pTarget = (pEntry->pTarget && pEntry->bTargetValid) ? pEntry->pTarget : nullptr;
        if (pOwner->nId == sub_0000000140CA9E50(pOwner, sub_000000014068FFD0(&tName, pTarget)))
        {
            sub_000000014066A700(pPanel, i, 0);
            return;
        }
    }
}
