struct sub_0000000140C79220Range
{
    const char* pBegin;
    const char* pEnd;
};

struct sub_0000000140C79220Iface
{
    virtual void Slot0();
    virtual void Slot1(void** ppContext, sub_0000000140C79220Range* pRange);
};

// The member at +0x1A0 is either the object itself or, with the low bit set, a tagged pointer to it.
union sub_0000000140C79220Holder
{
    unsigned char bTag;
    unsigned long long nTagged;
};

static __forceinline sub_0000000140C79220Iface* sub_0000000140C79220Get(sub_0000000140C79220Holder* pHolder)
{
    if (pHolder->bTag & 1)
        return (sub_0000000140C79220Iface*)(pHolder->nTagged & ~1ull);
    return (sub_0000000140C79220Iface*)pHolder;
}

struct sub_0000000140C79220Strc
{
    char pad0[0x1A0];
    sub_0000000140C79220Holder holder;
};

// 0x0000000140C79220
void sub_0000000140C79220(sub_0000000140C79220Strc* p, void* pContext, const char* pData, unsigned long long nSize)
{
    sub_0000000140C79220Holder* pHolder = &p->holder;
    if (sub_0000000140C79220Get(pHolder))
    {
        sub_0000000140C79220Range range;
        range.pBegin = pData;
        range.pEnd = pData + nSize;
        void* pLocal = pContext;
        sub_0000000140C79220Get(pHolder)->Slot1(&pLocal, &range);
    }
}
