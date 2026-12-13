struct Entry_140D69D40
{
    unsigned char aBytes[16];
};

struct Vector_140D69D40
{
    Entry_140D69D40* pData;
    unsigned long long nCount;
};

struct Owner_140D69D40
{
    void* pUnknown00;
    Vector_140D69D40* pEntries;         // 0x08
    int nUsed;                          // 0x10
    void* pCurrent;                     // 0x18
    bool bDirty;                        // 0x20
};

void sub_0000000140A7D770(Entry_140D69D40* pEntry);   // 0x0000000140A7D770

// 0x0000000140D69D40
void sub_0000000140D69D40(Owner_140D69D40* pOwner)
{
    pOwner->pCurrent = nullptr;
    pOwner->bDirty = false;
    pOwner->nUsed = 0;
    Vector_140D69D40* pEntries = pOwner->pEntries;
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
