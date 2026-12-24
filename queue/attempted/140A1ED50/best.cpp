struct Entry_140A1ED50
{
    unsigned char aBytes[16];
};

struct Vector_140A1ED50
{
    Entry_140A1ED50* pData;
    unsigned long long nCount;
};

struct Owner_140A1ED50
{
    void* pUnknown00;
    Vector_140A1ED50* pEntries;         // 0x08
    int nUsed;                          // 0x10
    void* pCurrent;                     // 0x18
};

void sub_0000000140A03A60(Entry_140A1ED50* pEntry);   // 0x0000000140A03A60

// 0x0000000140A1ED50
void sub_0000000140A1ED50(Owner_140A1ED50* pOwner)
{
    pOwner->pCurrent = nullptr;
    pOwner->nUsed = 0;
    Vector_140A1ED50* pEntries = pOwner->pEntries;
    if (pEntries)
    {
        int i = 0;
        long long nIndex = 0;
        while (static_cast<unsigned long long>(nIndex) < pEntries->nCount)
        {
            sub_0000000140A03A60(&pEntries->pData[nIndex]);
            pEntries = pOwner->pEntries;
            nIndex = ++i;
        }
        pEntries->nCount = 0;
    }
}
