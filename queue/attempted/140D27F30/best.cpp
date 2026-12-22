struct Owner_14013F370;
bool sub_000000014013F370(Owner_14013F370* pOwner, int nKey);   // 0x000000014013F370

struct Element_1400959F0 { unsigned long long a; };
struct Array_1400959F0
{
    Element_1400959F0* pData;
    unsigned long long nCount;
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;

    template <class T>
    void Append(T* const& pValue)
    {
        auto index = (Element_1400959F0*)&pValue - pData;
        if (nCount == nCapacity)
            Reserve(nCapacity + 1);
        Element_1400959F0* pSlot = &pData[nCount];
        pSlot->a = (unsigned long long)index < nCount ? pData[index].a : (unsigned long long)pValue;
        ++nCount;
    }
    void Reserve(unsigned long long);
};
void sub_00000001400959F0(Array_1400959F0*, unsigned long long);   // 0x00000001400959F0
inline void Array_1400959F0::Reserve(unsigned long long n) { sub_00000001400959F0(this, n); }

struct Filter_140D27F30
{
    char unk0x00[0xA8];
    void* pKeys;                            // 0xA8
};

struct Element_140D27F30
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void SetState(unsigned char nState, void* pExtra, void* pGroup);   // +0x10
    virtual void SetHighlight(bool bOn);                                         // +0x18
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07(); virtual void Slot08();
    virtual void Slot09(); virtual void Slot10(); virtual void Slot11(); virtual void Slot12();
    virtual int GetKey();                                                        // +0x68

    unsigned char nType;                    // 0x08
    char unk0x09[0x28 - 0x09];
    unsigned char nState;                   // 0x28
    char unk0x29[0x38 - 0x29];
    Filter_140D27F30* pFilter;              // 0x38
};

struct List_140D27F30
{
    char unk0x00[0x18];
    Array_1400959F0 tItems;                 // 0x18
};

struct Group_140D27F30
{
    char unk0x00[0x08];
    bool bApplyState;                       // 0x08
    bool bApplyHighlight;                   // 0x09
    unsigned char nState;                   // 0x0A
    bool bFiltered;                         // 0x0B
    char unk0x0C[0x10 - 0x0C];
    List_140D27F30* pList;                  // 0x10
    unsigned char nMode;                    // 0x18

    void Add(Element_140D27F30* pElement);
};

// Adds an element to the group: records it in the group's list in mode 2 when its state is 1, then (if it passes
// the filter) applies the group's state and highlight to it.
// 0x0000000140D27F30
void Group_140D27F30::Add(Element_140D27F30* pElement)
{
    List_140D27F30* pTarget = pList;
    if (pTarget && nMode == 2 && pElement->nState == 1)
        pTarget->tItems.Append(static_cast<void*>(pElement));
    if (bFiltered)
    {
        Filter_140D27F30* pCheck = pElement->pFilter;
        if (pCheck && pElement->nType == 2 && pCheck->pKeys)
        {
            if (!sub_000000014013F370((Owner_14013F370*)pCheck, pElement->GetKey()))
                return;
        }
    }
    if (bApplyState)
        pElement->SetState(nState, 0, pList);
    if (bApplyHighlight)
        pElement->SetHighlight(nState == 2 ? pElement->nState == 1 : false);
}
