struct Entry_1411D6060
{
    unsigned char aBytes[16];
};

struct Vector_1411D6060
{
    Entry_1411D6060* pData;
    unsigned long long nCount;
};

struct Owner_1411D6060
{
    void* pUnknown00;
    Vector_1411D6060* pEntries;         // 0x08
    int nUsed;                          // 0x10
    void* pCurrent;                     // 0x18
};

void sub_0000000140A7D770(Entry_1411D6060* pEntry);   // 0x0000000140A7D770

// 0x00000001411D6060
void sub_00000001411D6060(Owner_1411D6060* pOwner)
{
    pOwner->pCurrent = nullptr;
    pOwner->nUsed = 0;
    Vector_1411D6060* pEntries = pOwner->pEntries;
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
