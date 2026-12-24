// When the owner's current mode has entries, marks the owner, refreshes it, and gives the current slot's view its value.

struct Settings_14049AC50
{
    char aUnk00[0xDC4];
    int nMode;                              // 0xDC4
};

#pragma pack(push, 4)
struct View_14049ACC0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18();
    virtual void SetValue(unsigned long long nValue);   // 0x98

    char aUnk08[0x544 - 8];
    unsigned long long nValue;              // 0x544
};
#pragma pack(pop)

struct ViewList_14049ACC0
{
    char aUnk00[0x58];
    View_14049ACC0** ppViews;               // 0x58
    unsigned long long nCount;              // 0x60
};

struct State_14049ACC0
{
    char aUnk00[0xD8];
    ViewList_14049ACC0* pViews;             // 0xD8
    char aUnkE0[0x68];
    int nSlot;                              // 0x148
};

struct Owner_14049B870
{
    char aUnk00[0x170];
    Settings_14049AC50* pSettings;          // 0x170
    State_14049ACC0* pState;                // 0x178
    char aUnk180[0x80];
    bool bDirty;                            // 0x200
};

extern int g_0000000141D26560;   // 0x0000000141D26560
extern int g_0000000141D265A0;   // 0x0000000141D265A0

void sub_000000014049B8E0(Owner_14049B870* p);   // 0x000000014049B8E0

inline unsigned long long GetCount_14049AC50(int nMode)
{
    return !nMode ? (*(unsigned long long*)&g_0000000141D26560) : (*(unsigned long long*)&g_0000000141D265A0);
}

// 0x000000014049ACC0
void sub_000000014049ACC0(Owner_14049B870* pThis)
{
    if (!GetCount_14049AC50(pThis->pSettings->nMode))
        return;
    pThis->bDirty = true;
    sub_000000014049B8E0(pThis);
    ViewList_14049ACC0* pList = pThis->pState->pViews;
    if ((int)pList->nCount <= 0)
        return;
    int nSlot = pThis->pState->nSlot;
    View_14049ACC0* pView = (nSlot >= 0 && (unsigned long long)(unsigned int)nSlot < pList->nCount) ? pList->ppViews[nSlot] : 0;
    pView->SetValue(pView->nValue);
}
