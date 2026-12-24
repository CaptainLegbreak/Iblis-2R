// Finds the entry whose name equals the given text in the holder's list, or null (also when there is no list).
extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);
#pragma function(memcmp)


struct Text_000000014063DD10
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
};

inline int CompareText_000000014063DD10(const char* pA, unsigned long long nA, const char* pB, unsigned long long nB)
{
    unsigned long long n = nB >= nA ? nA : nB;
    if (n != 0)
    {
        int nResult = memcmp(pA, pB, n);
        if (nResult != 0)
            return nResult;
    }
    return (int)(nA - nB);
}

struct Entry_000000014063DD10
{
    char pad00[0x10];
    Text_000000014063DD10 tName;            // 0x10
};

struct List_000000014063DD10
{
    Entry_000000014063DD10** ppData;        // 0x00
    unsigned long long nCount;              // 0x08
};

struct Holder_000000014063DD10
{
    List_000000014063DD10* pList;           // 0x00
};

static __forceinline Entry_000000014063DD10* FindInList_000000014063DD10(List_000000014063DD10* pList, const Text_000000014063DD10* pName)
{
    Entry_000000014063DD10** pp = pList->ppData;
    if (pp == pList->ppData + pList->nCount)
        return 0;
    unsigned long long nLength = pName->nLength;
    const char* pText = pName->pText;
    do
    {
        Entry_000000014063DD10* pEntry = *pp;
        if (CompareText_000000014063DD10(pEntry->tName.pText, pEntry->tName.nLength, pText, nLength) == 0)
            return pEntry;
        ++pp;
    } while (pp != pList->ppData + pList->nCount);
    return 0;
}

// 0x000000014063DD10
Entry_000000014063DD10* sub_000000014063DD10(Holder_000000014063DD10* pThis, const Text_000000014063DD10* pName)
{
    List_000000014063DD10* pList = pThis->pList;
    if (pList)
        return FindInList_000000014063DD10(pList, pName);
    return 0;
}
