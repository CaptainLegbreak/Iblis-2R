struct Range_140DB42C0
{
    void* pFirst;               // 0x00
    void* pSecond;              // 0x08
};

struct Owner_140DB42C0
{
    char _pad000[0x108];
    Range_140DB42C0 tRange;     // 0x108
};

// 0x0000000140DB42C0
int sub_0000000140DB42C0(Owner_140DB42C0* pOwner, Range_140DB42C0** ppRange)
{
    Range_140DB42C0* pRange = *ppRange;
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
