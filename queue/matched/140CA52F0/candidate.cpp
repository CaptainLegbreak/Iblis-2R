struct Owner_140119F30;
bool sub_0000000140119F30(Owner_140119F30* pOwner, int nKey); // 0x0000000140119F30

struct Element_1400850D0
{
    unsigned long long a;
};
struct Array_1400850D0
{
    Element_1400850D0* pData;
    unsigned long long nCount;
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;

    template <class T>
    void Append(T* const& pValue)
    {
        auto index = (Element_1400850D0*)&pValue - pData;
        if (nCount == nCapacity)
            Reserve(nCapacity + 1);
        Element_1400850D0* pSlot = &pData[nCount];
        if ((unsigned long long)index < nCount) pSlot->a = pData[index].a; else pSlot->a = (unsigned long long)pValue;
        ++nCount;
    }
    void Reserve(unsigned long long);
};
void sub_00000001400850D0(Array_1400850D0*, unsigned long long); // 0x00000001400850D0
inline void Array_1400850D0::Reserve(unsigned long long n)
{
    sub_00000001400850D0(this, n);
}

struct Filter_140CA52F0
{
    char unk0x00[0xA8];
    void* pKeys; // 0xA8
};

struct Element_140CA52F0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void SetState(unsigned char nState, void* pExtra, void* pGroup); // +0x10
    virtual void SetHighlight(bool bOn);                                     // +0x18
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual int GetKey(); // +0x68

    unsigned char nType; // 0x08
    char unk0x09[0x28 - 0x09];
    unsigned char nState; // 0x28
    char unk0x29[0x38 - 0x29];
    Filter_140CA52F0* pFilter; // 0x38
};

struct List_140CA52F0
{
    char unk0x00[0x18];
    Array_1400850D0 tItems; // 0x18
};

struct Group_140CA52F0
{
    char unk0x00[0x08];
    bool bApplyState;     // 0x08
    bool bApplyHighlight; // 0x09
    unsigned char nState; // 0x0A
    bool bFiltered;       // 0x0B
    char unk0x0C[0x10 - 0x0C];
    List_140CA52F0* pList; // 0x10
    unsigned char nMode;   // 0x18

    void Add(Element_140CA52F0* pElement);
};

// Adds an element to the group: records it in the group's list in mode 2 when its state is 1, then (if it passes
// the filter) applies the group's state and highlight to it.
// 0x0000000140CA52F0
void Group_140CA52F0::Add(Element_140CA52F0* pElement)
{
    List_140CA52F0* pTarget = pList;
    if (pTarget && nMode == 2 && pElement->nState == 1)
        pTarget->tItems.Append(static_cast<void*>(pElement));
    if (bFiltered)
    {
        Filter_140CA52F0* pCheck = pElement->pFilter;
        if (pCheck && pElement->nType == 2 && pCheck->pKeys)
        {
            if (!sub_0000000140119F30((Owner_140119F30*)pCheck, pElement->GetKey()))
                return;
        }
    }
    if (bApplyState)
        pElement->SetState(nState, 0, pList);
    if (bApplyHighlight)
    {
        auto t_3132 = nState == 2 ? pElement->nState == 1 : false;
        pElement->SetHighlight(t_3132);
    }
}
