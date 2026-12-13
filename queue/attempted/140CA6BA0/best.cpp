// Reports the stored size through either or both out-pointers; -1 when nothing is attached.

struct Holder
{
    void* pVtbl;
    void* pData;
    unsigned int nSize;
};

// 0x0000000140CA6BA0
int sub_0000000140CA6BA0(Holder* pHolder, unsigned long long* pSize, unsigned long long* pCapacity)
{
    if (!pHolder->pData)
    {
        return -1;
    }
    if (pSize)
    {
        *pSize = pHolder->nSize;
    }
    if (pCapacity)
    {
        *pCapacity = pHolder->nSize;
    }
    return 0;
}
