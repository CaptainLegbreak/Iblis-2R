struct sub_0000000140BFDC90Range
{
    const char* pBegin;
    const char* pEnd;
};

struct sub_0000000140BFDC90Iface
{
    virtual void Slot0();
    virtual void Slot1(void** ppContext, sub_0000000140BFDC90Range* pRange);
};

// The member at +0x1A0 is either the object itself or, with the low bit set, a tagged pointer to it.
union sub_0000000140BFDC90Holder
{
    unsigned char bTag;
    unsigned long long nTagged;
};

static __forceinline sub_0000000140BFDC90Iface* sub_0000000140BFDC90Get(sub_0000000140BFDC90Holder* pHolder)
{
    if (pHolder->bTag & 1)
        return (sub_0000000140BFDC90Iface*)(pHolder->nTagged & ~1ull);
    return (sub_0000000140BFDC90Iface*)pHolder;
}

struct sub_0000000140BFDC90Strc
{
    char pad0[0x1A0];
    sub_0000000140BFDC90Holder holder;
};

// 0x0000000140BFDC90
void sub_0000000140BFDC90(sub_0000000140BFDC90Strc* p, void* pContext, const char* pData, unsigned long long nSize)
{
    sub_0000000140BFDC90Holder* pHolder = &p->holder;
    if (sub_0000000140BFDC90Get(pHolder))
    {
        sub_0000000140BFDC90Range range;
        range.pBegin = pData;
        range.pEnd = pData + nSize;
        void* pLocal = pContext;
        sub_0000000140BFDC90Get(pHolder)->Slot1(&pLocal, &range);
    }
}
