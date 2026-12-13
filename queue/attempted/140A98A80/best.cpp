struct Entry_140A98A80
{
    unsigned char aBytes[16];
};

struct Vector_140A98A80
{
    Entry_140A98A80* pData;
    unsigned long long nCount;
};

struct Owner_140A98A80
{
    void* pUnknown00;
    Vector_140A98A80* pEntries;         // 0x08
    int nUsed;                          // 0x10
    void* pCurrent;                     // 0x18
};

void sub_0000000140A7D770(Entry_140A98A80* pEntry);   // 0x0000000140A7D770

// 0x0000000140A98A80
void sub_0000000140A98A80(Owner_140A98A80* pOwner)
{
    pOwner->pCurrent = nullptr;
    pOwner->nUsed = 0;
    Vector_140A98A80* pEntries = pOwner->pEntries;
    if (pEntries)
    {
        int i = 0;
        long long nIndex = 0;
        while (static_cast<unsigned long long>(nIndex) < pEntries->nCount)
        {
            sub_0000000140A7D770(&pEntries->pData[nIndex]);
            pEntries = pOwner->pEntries;
            nIndex = ++i;
        }
        pEntries->nCount = 0;
    }
}
