struct Source_1409D11F0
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

struct Inner_1409D11F0
{
    char pad00[0x28];
    void* pContext;     // 0x28
};

struct Owner_1409D11F0
{
    char pad00[0x20];
    Inner_1409D11F0* pInner;        // 0x20
    char pad28[0x260];
    Source_1409D11F0* pSource;      // 0x288
};

struct Visit_1409D11F0
{
    void** ppItem;
    Owner_1409D11F0* pThis;
    unsigned long long* pIndex;
};

void sub_00000001409A51B0(void* pContext);   // 0x00000001409A51B0
void sub_00000001409D12B0(Visit_1409D11F0* pVisit);   // 0x00000001409D12B0

// 0x00000001409D11F0
void sub_00000001409D11F0(Owner_1409D11F0* pThis)
{
    sub_00000001409A51B0(pThis->pInner->pContext);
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
                    Visit_1409D11F0 tVisit = { &pItem, pThis, &nIndex };
                    sub_00000001409D12B0(&tVisit);
                }
            }
            pThis->pSource->EndEnum();
        }
    }
}
