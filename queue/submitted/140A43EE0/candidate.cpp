struct Source_140A43EE0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void EndEnum();                                                             // 0x20
    virtual long GetItem(unsigned long long nIndex, unsigned long long nFlags, void** ppItem);   // 0x28
    virtual void Slot06();
    virtual void Slot07();
    virtual unsigned long long GetCount();                                              // 0x40
};

struct Inner_140A43EE0
{
    char pad00[0x28];
    void* pContext;     // 0x28
};

struct Owner_140A43EE0
{
    char pad00[0x20];
    Inner_140A43EE0* pInner;        // 0x20
    char pad28[0x260];
    Source_140A43EE0* pSource;      // 0x288
};

struct Visit_140A43EE0
{
    void** ppItem;
    Owner_140A43EE0* pThis;
    unsigned long long* pIndex;
};

void sub_0000000140A17DC0(void* pContext);   // 0x0000000140A17DC0
void sub_0000000140A43FA0(Visit_140A43EE0* pVisit);   // 0x0000000140A43FA0

// 0x0000000140A43EE0
void sub_0000000140A43EE0(Owner_140A43EE0* pThis)
{
    sub_0000000140A17DC0(pThis->pInner->pContext);
    if (pThis->pSource)
    {
        unsigned long long nCount = pThis->pSource->GetCount();
        if (nCount)
        {
            for (unsigned long long nIndex = 0; nIndex < nCount; ++nIndex)
            {
                void* pItem;
                if (pThis->pSource->GetItem(nIndex, 0, &pItem) >= 0)
                {
                    Visit_140A43EE0 tVisit = { &pItem, pThis, &nIndex };
                    sub_0000000140A43FA0(&tVisit);
                }
            }
            pThis->pSource->EndEnum();
        }
    }
}
