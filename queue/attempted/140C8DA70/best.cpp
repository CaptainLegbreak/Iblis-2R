extern "C" int __cdecl memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);

struct StringView_140C8DA70
{
    const char* pData;              // 0x00
    unsigned long long nSize;       // 0x08
};

struct Entry_140C8DA70
{
    char unk0x00[0x18];
    const char* pName;              // 0x18
    unsigned long long nNameLength; // 0x20
};

struct Owner_140C8DA70
{
    char unk0x000[0x188];
    Entry_140C8DA70** ppEntries;    // 0x188
    unsigned long long nEntries;    // 0x190
};

inline int Compare_140C8DA70(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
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

inline Entry_140C8DA70** Find_140C8DA70(Entry_140C8DA70** ppIt, Entry_140C8DA70** ppEnd, StringView_140C8DA70 tName)
{
    for (; ppIt != ppEnd; ++ppIt)
    {
        if (Compare_140C8DA70((*ppIt)->pName, (*ppIt)->nNameLength, tName.pData, tName.nSize) == 0)
            break;
    }
    return ppIt;
}

// 0x0000000140C8DA70
Entry_140C8DA70* sub_0000000140C8DA70(Owner_140C8DA70* pOwner, const StringView_140C8DA70* pName)
{
    Entry_140C8DA70** ppIt = Find_140C8DA70(pOwner->ppEntries, pOwner->ppEntries + pOwner->nEntries, *pName);
    if (ppIt == pOwner->ppEntries + pOwner->nEntries)
        return nullptr;
    return *ppIt;
}
