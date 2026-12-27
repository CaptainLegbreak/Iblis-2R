#include <string.h>
// Finds the entry of a given name in an owner's list, or null.
struct StringView_140C8DA70
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    int Compare(const char* pOther, unsigned long long nOther) const
    {
        const unsigned long long nLeft = nSize;
        unsigned long long nCount = nLeft;
        if (nOther < nCount)
            nCount = nOther;
        const int nResult = nCount ? memcmp(pData, pOther, nCount) : 0;
        if (nResult != 0)
            return nResult;
        return (int)nSize - (int)nOther;
    }
};

struct Entry_140C8DA70
{
    char _unk0x00[0x18];
    StringView_140C8DA70 tName;             // 0x18
};

// The owner's list holds its entries through pointers of this kind.
struct EntryPtr_140C8DA70
{
    Entry_140C8DA70* pEntry;                // 0x00

    Entry_140C8DA70* operator->() const
    {
        return pEntry;
    }
};

struct List_140C8DA70
{
    EntryPtr_140C8DA70* pEntries;           // 0x00
    unsigned long long nEntries;            // 0x08

    EntryPtr_140C8DA70* begin()
    {
        return pEntries;
    }

    EntryPtr_140C8DA70* end()
    {
        return pEntries + nEntries;
    }
};

struct Owner_140C8DA70
{
    char _unk0x00[0x180];
    List_140C8DA70 tList;                   // 0x180
};

struct HasName_140C8DA70
{
    const StringView_140C8DA70* pName;      // 0x00

    bool operator()(const EntryPtr_140C8DA70& pEntry) const
    {
        return pEntry->tName.Compare(pName->pData, pName->nSize) == 0;
    }
};

template <typename Iterator, typename Predicate>
inline Iterator FindIf(Iterator pFirst, Iterator pLast, Predicate pred)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (pred(*pFirst))
            break;
    }
    return pFirst;
}

// 0x0000000140C8DA70
Entry_140C8DA70* sub_0000000140C8DA70(Owner_140C8DA70* pOwner, const StringView_140C8DA70* pName)
{
    EntryPtr_140C8DA70* pFound = FindIf(pOwner->tList.begin(), pOwner->tList.end(), HasName_140C8DA70{ pName });
    return pFound == pOwner->tList.end() ? nullptr : pFound->pEntry;
}
