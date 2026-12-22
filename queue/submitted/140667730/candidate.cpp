struct Entry_0000000140667730
{
    void* pVtbl;                    // 0x00
    const char* szName;             // 0x08
};

struct Vector_0000000140667730
{
    Entry_0000000140667730** pData; // 0x00
    unsigned long long nCount;      // 0x08
};

struct Object_0000000140667730
{
    char _unk0x00[0x58];
    Vector_0000000140667730 tEntries;   // 0x58
};

struct Object_1406683D0;
struct OwnedVector_140668310;
Object_1406683D0** sub_0000000140668310(OwnedVector_140668310* pVector, Object_1406683D0** ppWhere);   // 0x0000000140668310

inline bool IsSameName(const char* szLeft, const char* szRight)
{
    int nLeft = (unsigned char)*szLeft++;
    auto value1 = (unsigned char)*szRight++;
    int nRight = value1;
    while (nLeft)
    {
        if (nLeft != nRight)
            return false;
        auto value2 = *szLeft++;
        nLeft = (unsigned char)value2;
        nRight = (unsigned char)*szRight++;
    }
    return nLeft == nRight;
}

__forceinline bool RemoveSame(Object_0000000140667730* pObject, const Entry_0000000140667730* pLike)
{
    Entry_0000000140667730** ppEntry = pObject->tEntries.pData;
    Vector_0000000140667730* pEntries = &pObject->tEntries;
    Entry_0000000140667730** ppEnd = ppEntry + *(const unsigned long long volatile*)&pObject->tEntries.nCount;
    for (; ppEntry != ppEnd; ++ppEntry)
    {
        if (IsSameName((*ppEntry)->szName, pLike->szName))
        {
            sub_0000000140668310((OwnedVector_140668310*)pEntries, (Object_1406683D0**)ppEntry);
            return true;
        }
    }
    return false;
}

inline Entry_0000000140667730* At(const Object_0000000140667730* p, int n)
{
    if (n >= 0 && (unsigned int)n < p->tEntries.nCount)
        return p->tEntries.pData[n];
    return nullptr;
}

// Removes the first entry that has the same name as the entry at the given index; tells whether one was removed.
// 0x0000000140667730
bool sub_0000000140667730(Object_0000000140667730* pObject, int nIndex)
{
    Entry_0000000140667730* pEntry = At(pObject, nIndex);
    if (!pEntry)
        return false;
    return RemoveSame(pObject, pEntry);
}
