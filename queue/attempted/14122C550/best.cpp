struct Entry_14122C550
{
    unsigned char aBytes[16];
};

struct Vector_14122C550
{
    Entry_14122C550* pData;
    unsigned long long nCount;
};

struct Owner_14122C550
{
    void* pUnknown00;
    Vector_14122C550* pEntries;         // 0x08
    int nUsed;                          // 0x10
};

void sub_0000000140A7D770(Entry_14122C550* pEntry);   // 0x0000000140A7D770

// 0x000000014122C550
void sub_000000014122C550(Owner_14122C550* pOwner)
{
    pOwner->nUsed = 0;
    Vector_14122C550* pEntries = pOwner->pEntries;
    if (pEntries)
    {
        for (int i = 0; i < pEntries->nCount; ++i)
        {
            sub_0000000140A7D770(&pEntries->pData[i]);
            pEntries = pOwner->pEntries;
        }
        pEntries->nCount = 0;
    }
}
