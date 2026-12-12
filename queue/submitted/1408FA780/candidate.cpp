struct Entry_1408FA780
{
    char aData[0x188];
};

struct EntryList_1408FA780
{
    Entry_1408FA780 aEntries[32];   // 0x0000
    long long nCount;               // 0x3100
};

void sub_00000001408FA7C0(Entry_1408FA780* pEntry, const void* pSource);   // 0x00000001408FA7C0

// 0x00000001408FA780
long long sub_00000001408FA780(EntryList_1408FA780* pList, void* pUnused, const void* pSource)
{
    long long nIndex = pList->nCount++;
    sub_00000001408FA7C0(&pList->aEntries[nIndex], pSource);
    return nIndex;
}
