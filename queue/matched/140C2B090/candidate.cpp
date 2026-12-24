// Reports the stored size through either or both out-pointers; -1 when nothing is attached.

struct Holder
{
    void* pVtbl;
    void* ppHead;
    unsigned int nHasBits;
};

// 0x0000000140C2B090
int sub_0000000140C2B090(Holder* pHolder, unsigned long long* pSize, unsigned long long* pCapacity)
{
    if (!pHolder->ppHead)
    {
        return -1;
    }
    if (pSize)
    {
        *pSize = pHolder->nHasBits;
    }
    if (pCapacity)
    {
        *pCapacity = pHolder->nHasBits;
    }
    return 0;
}
