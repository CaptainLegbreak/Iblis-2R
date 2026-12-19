// Finds the entry whose name equals the given text in the holder's list, or null (also when there is no list).
extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);
#pragma function(memcmp)


struct Text_00000001406AD4D0
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
};

inline int CompareText_00000001406AD4D0(const char* pA, unsigned long long nA, const char* pB, unsigned long long nB)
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

struct Entry_00000001406AD4D0
{
    char pad00[0x10];
    Text_00000001406AD4D0 tName;            // 0x10
};

struct List_00000001406AD4D0
{
    Entry_00000001406AD4D0** ppData;        // 0x00
    unsigned long long nCount;              // 0x08
};

struct Holder_00000001406AD4D0
{
    List_00000001406AD4D0* pList;           // 0x00
};

static __forceinline Entry_00000001406AD4D0* FindInList_00000001406AD4D0(List_00000001406AD4D0* pList, const Text_00000001406AD4D0* pName)
{
    Entry_00000001406AD4D0** pp = pList->ppData;
    if (pp == pList->ppData + pList->nCount)
        return 0;
    unsigned long long nLength = pName->nLength;
    const char* pText = pName->pText;
    do
    {
        Entry_00000001406AD4D0* pEntry = *pp;
        if (CompareText_00000001406AD4D0(pEntry->tName.pText, pEntry->tName.nLength, pText, nLength) == 0)
            return pEntry;
        ++pp;
    } while (pp != pList->ppData + pList->nCount);
    return 0;
}

// 0x00000001406AD4D0
Entry_00000001406AD4D0* sub_00000001406AD4D0(Holder_00000001406AD4D0* pThis, const Text_00000001406AD4D0* pName)
{
    List_00000001406AD4D0* pList = pThis->pList;
    if (pList)
        return FindInList_00000001406AD4D0(pList, pName);
    return 0;
}
