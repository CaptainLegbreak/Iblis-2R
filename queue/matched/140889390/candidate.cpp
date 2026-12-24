struct Entry_140889390
{
    char aData[0x188];
};

struct EntryList_140889390
{
    Entry_140889390 aEntries[32];   // 0x0000
    long long nCount;               // 0x3100
};

void sub_00000001408893D0(Entry_140889390* pEntry, const void* pSource);   // 0x00000001408893D0

// 0x0000000140889390
long long sub_0000000140889390(EntryList_140889390* pList, void* pUnused, const void* pSource)
{
    long long nIndex = pList->nCount++;
    sub_00000001408893D0(&pList->aEntries[nIndex], pSource);
    return nIndex;
}
