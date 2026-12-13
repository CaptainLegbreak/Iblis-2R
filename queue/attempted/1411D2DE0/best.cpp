struct Entry_1411D2DE0
{
    unsigned char aBytes[16];
};

struct Vector_1411D2DE0
{
    Entry_1411D2DE0* pData;
    unsigned long long nCount;
};

struct Owner_1411D2DE0
{
    void* pUnknown00;
    Vector_1411D2DE0* pEntries;         // 0x08
    int nUsed;                          // 0x10
    unsigned char aUnknown14[4];
    bool bFlag;                         // 0x18
};

void sub_0000000140A7D770(Entry_1411D2DE0* pEntry);   // 0x0000000140A7D770

// 0x00000001411D2DE0
void sub_00000001411D2DE0(Owner_1411D2DE0* pOwner)
{
    pOwner->bFlag = false;
    pOwner->nUsed = 0;
    Vector_1411D2DE0* pEntries = pOwner->pEntries;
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
