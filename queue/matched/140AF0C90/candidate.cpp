extern "C" unsigned long long wcslen(const wchar_t* szText);

struct List_140AF0C90
{
    char pad0[8];
    wchar_t** ppItems;   // 0x08
    char pad10[0x38 - 0x10];
    int nIndex;          // 0x38
    int nCount;          // 0x3C
};

// 0x0000000140AF0C90
const wchar_t* sub_0000000140AF0C90(List_140AF0C90* pList, int* pLength)
{
    int nIndex = pList->nIndex;
    if (nIndex >= pList->nCount)
        return nullptr;

    wchar_t* szItem = pList->ppItems[nIndex];
    pList->nIndex = nIndex + 1;
    if (pLength)
        *pLength = (int)wcslen(szItem);
    return szItem;
}
