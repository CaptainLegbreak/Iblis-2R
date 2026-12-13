struct Range_140E38590
{
    void* pFirst;               // 0x00
    void* pSecond;              // 0x08
};

struct Owner_140E38590
{
    char _pad000[0x108];
    Range_140E38590 tRange;     // 0x108
};

// 0x0000000140E38590
int sub_0000000140E38590(Owner_140E38590* pOwner, Range_140E38590** ppRange)
{
    Range_140E38590* pRange = *ppRange;
    if (pRange)
    {
        pOwner->tRange.pFirst = pRange->pFirst;
        pOwner->tRange.pSecond = pRange->pSecond;
    }
    else
    {
        pOwner->tRange.pFirst = nullptr;
        pOwner->tRange.pSecond = nullptr;
    }
    return 0;
}
