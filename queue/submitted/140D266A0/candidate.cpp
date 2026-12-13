struct Item_140D266A0
{
    char pad000[0x12E];
    short nMinor;                           // 0x12E
    short nMajor;                           // 0x130
};

struct Source_140D266A0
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
    virtual Item_140D266A0* GetItem();
};

// 0x0000000140D266A0
bool sub_0000000140D266A0(void* pThis, Source_140D266A0* pLeft, Source_140D266A0* pRight)
{
    Item_140D266A0* pA = pLeft->GetItem();
    Item_140D266A0* pB = pRight->GetItem();
    if (pA->nMajor != pB->nMajor)
        return pA->nMajor < pB->nMajor;
    return pA->nMinor < pB->nMinor;
}
