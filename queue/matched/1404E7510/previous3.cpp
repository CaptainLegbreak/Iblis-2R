// When the owner's current mode has entries, marks the owner, refreshes it, and gives the current slot's view its value.

struct Settings_1404E74A0
{
    char aUnk00[0xDC4];
    int nMode;                              // 0xDC4
};

#pragma pack(push, 4)
struct View_1404E7510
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

struct ViewList_1404E7510
{
    char aUnk00[0x58];
    View_1404E7510** ppViews;               // 0x58
    unsigned long long nCount;              // 0x60
};

struct State_1404E7510
{
    char aUnk00[0xD8];
    ViewList_1404E7510* pViews;             // 0xD8
    char aUnkE0[0x68];
    int nSlot;                              // 0x148
};

struct Owner_1404E80C0
{
    char aUnk00[0x170];
    Settings_1404E74A0* pSettings;          // 0x170
    State_1404E7510* pState;                // 0x178
    char aUnk180[0x80];
    bool bDirty;                            // 0x200
};

extern int g_0000000141E157E0;   // 0x0000000141E157E0
// iblis: differs the list's count is compared here as a 64-bit size
extern int g_0000000141E15820;   // 0x0000000141E15820
// iblis: differs the list's count is compared here as a 64-bit size

void sub_00000001404E8130(Owner_1404E80C0* p);   // 0x00000001404E8130

inline unsigned long long GetCount_1404E74A0(int nMode)
{
    return !nMode ? (*(unsigned long long*)&g_0000000141E157E0) : (*(unsigned long long*)&g_0000000141E15820);
}

// 0x00000001404E7510
void sub_00000001404E7510(Owner_1404E80C0* pThis)
{
    if (!GetCount_1404E74A0(pThis->pSettings->nMode))
        return;
    pThis->bDirty = true;
    sub_00000001404E8130(pThis);
    ViewList_1404E7510* pList = pThis->pState->pViews;
    if ((int)pList->nCount <= 0)
        return;
    int nSlot = pThis->pState->nSlot;
    View_1404E7510* pView = (nSlot >= 0 && (unsigned long long)(unsigned int)nSlot < pList->nCount) ? pList->ppViews[nSlot] : 0;
    pView->SetValue(pView->nValue);
}
