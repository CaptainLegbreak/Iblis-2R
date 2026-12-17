extern "C" int __cdecl memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);

struct StringView_140D10430
{
    const char* pData;              // 0x00
    unsigned long long nSize;       // 0x08
};

struct Entry_140D10430
{
    char unk0x00[0x18];
    const char* pName;              // 0x18
    unsigned long long nNameLength; // 0x20
};

struct Owner_140D10430
{
    char unk0x000[0x188];
    Entry_140D10430** ppEntries;    // 0x188
    unsigned long long nEntries;    // 0x190
};

inline int Compare_140D10430(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    unsigned long long nCount = nRight < nLeft ? nRight : nLeft;
    if (nCount)
    {
        int nResult = memcmp(pLeft, pRight, nCount);
        if (nResult)
            return nResult;
    }
    return (int)nLeft - (int)nRight;
}

inline Entry_140D10430** Find_140D10430(Entry_140D10430** ppIt, Entry_140D10430** ppEnd, StringView_140D10430 tName)
{
    for (; ppIt != ppEnd; ++ppIt)
    {
        if (Compare_140D10430((*ppIt)->pName, (*ppIt)->nNameLength, tName.pData, tName.nSize) == 0)
            break;
    }
    return ppIt;
}

// 0x0000000140D10430
Entry_140D10430* sub_0000000140D10430(Owner_140D10430* pOwner, const StringView_140D10430* pName)
{
    Entry_140D10430** ppIt = Find_140D10430(pOwner->ppEntries, pOwner->ppEntries + pOwner->nEntries, *pName);
    if (ppIt == pOwner->ppEntries + pOwner->nEntries)
        return nullptr;
    return *ppIt;
}
