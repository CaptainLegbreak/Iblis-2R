struct Child_1408C3670
{
    virtual void S0();
    virtual void S1();
    virtual void S2();
    virtual void S3();
    virtual void S4();
    virtual void S5();
    virtual void S6();
    virtual void Reset(void* pContext);     // +0x38
};

struct Item_1408C3670
{
    virtual void Destroy(int nFlags);
    char pad08[0x60];
};

struct ItemArray_1408C3670
{
    Item_1408C3670* pData;                  // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    void SetCount(unsigned int nNewCount)
    {
        unsigned int nOldCount = nCount;
        Item_1408C3670* pEnd = pData + nOldCount;
        for (long long i = (int)(nNewCount - nOldCount); i < 0; ++i)
            pEnd[i].Destroy(0);
        nCount = nNewCount;
    }
};

struct ChildArray_1408C3670
{
    Child_1408C3670** pData;                // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    Child_1408C3670** begin() const { return pData; }
    Child_1408C3670** end() const { return pData + nCount; }
};

struct Owner_1408C3670
{
    char pad00[0x30];
    int nState;                             // 0x30
    char pad34[4];
    ItemArray_1408C3670 tItems;             // 0x38
    char pad48[0x08];
    int n50;                                // 0x50
    char pad54[0x0C];
    ChildArray_1408C3670 tChildren;         // 0x60
};

// Resets every child with the context and destroys the 0x68-byte items.
// 0x00000001408C3670
void sub_00000001408C3670(Owner_1408C3670* pThis, void* pContext)
{
    pThis->nState = 0;
    for (Child_1408C3670* pChild : pThis->tChildren)
        pChild->Reset(pContext);

    pThis->tItems.SetCount(0);
    pThis->n50 = 0;
}
