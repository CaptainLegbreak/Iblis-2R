struct Entry_14123FC90
{
    unsigned char aBytes[16];
};

struct Vector_14123FC90
{
    Entry_14123FC90* pData;
    unsigned long long nCount;
};

struct Owner_14123FC90
{
    void* pUnknown00;
    Vector_14123FC90* pEntries;         // 0x08
    int nUsed;                          // 0x10
    unsigned char aUnknown14[4];
    void* pFirst;                       // 0x18
    void* pSecond;                      // 0x20
};

void sub_0000000140A7D770(Entry_14123FC90* pEntry);   // 0x0000000140A7D770

// 0x000000014123FC90
void sub_000000014123FC90(Owner_14123FC90* pOwner)
{
    pOwner->pFirst = nullptr;
    pOwner->pSecond = nullptr;
    pOwner->nUsed = 0;
    Vector_14123FC90* pEntries = pOwner->pEntries;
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
