struct Entry_14123F980
{
    unsigned char aBytes[16];
};

struct Vector_14123F980
{
    Entry_14123F980* pData;
    unsigned long long nCount;
};

struct Owner_14123F980
{
    void* pUnknown00;
    Vector_14123F980* pEntries;         // 0x08
    int nUsed;                          // 0x10
    unsigned char aUnknown14[4];
    bool bFlag;                         // 0x18
};

void sub_0000000140A7D770(Entry_14123F980* pEntry);   // 0x0000000140A7D770

// 0x000000014123F980
void sub_000000014123F980(Owner_14123F980* pOwner)
{
    pOwner->bFlag = false;
    pOwner->nUsed = 0;
    Vector_14123F980* pEntries = pOwner->pEntries;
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
