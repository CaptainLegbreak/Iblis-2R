// iblis: std:c++17
struct Owner_14013F370;
bool sub_000000014013F370(Owner_14013F370* pOwner, int nKey);   // 0x000000014013F370

struct Filter_140D25E20
{
    char unk0x00[0xA8];
    void* pKeys;                            // 0xA8
};

struct Settings_140D25E20
{
    char unk0x00[0x0A];
    bool bFiltered;                         // 0x0A
};

struct Element_140D25E20
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual void Slot05(); virtual void Slot06(); virtual void Slot07(); virtual void Slot08(); virtual void Slot09();
    virtual void Slot10(); virtual void Slot11(); virtual void Slot12();
    virtual int GetKey();                   // +0x68

    unsigned char nType;                    // 0x08
    char unk0x09[0x28 - 0x09];
    unsigned char nState;                   // 0x28
    char unk0x29[0x58 - 0x29];
};

struct Group_140D25E20
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void SetState(unsigned char nState, bool bNotify, void* pExtra);   // +0x10

    char unk0x08[0x10 - 0x08];
    Settings_140D25E20* pSettings;          // 0x10
    char unk0x18[0x28 - 0x18];
    unsigned char nState;                   // 0x28
    char unk0x29[0x38 - 0x29];
    Filter_140D25E20* pFilter;              // 0x38
    char unk0x40[0x48 - 0x40];
    Element_140D25E20* pElements;           // 0x48
    unsigned long long nElements;           // 0x50

    void Refresh(bool bNotify);
};

// Sets the group's state from its elements: the shared state of every element that is not of type 3 (and passes
// the filter when the settings ask for one), or 2 when they differ; does nothing if that is the current state.
// 0x0000000140D25E20
void Group_140D25E20::Refresh(bool bNotify)
{
    if (!pFilter || !pSettings)
        return;
    const unsigned long long nCount = nElements;
    if (nCount < 1)
        return;
    bool bFound = false;
    unsigned char nShared;
    for (int i = 0; i < nCount; i++)
    {
        Element_140D25E20* pElement = &pElements[i];
        if (pElement->nType == 3)
            continue;
        if (pSettings->bFiltered)
        {
            // non-original: the value held in a class of one member, which settles the registers
            struct Value_pCheck_3_140D25E20 { Filter_140D25E20* v; }; Value_pCheck_3_140D25E20 tValue_pCheck; tValue_pCheck.v = pFilter; Filter_140D25E20*& pCheck = tValue_pCheck.v;
            if (pCheck->pKeys && !sub_000000014013F370((Owner_14013F370*)pCheck, pElement->GetKey()))
                continue;
        }
        const unsigned char nState = pElements[i].nState;
        if (!bFound)
        {
            nShared = nState;
            bFound = true;
        }
        else if (nState != nShared)
        {
            nShared = 2;
            break;
        }
    }
    if (bFound && nShared != nState)
        SetState(nShared, bNotify, 0);
}
