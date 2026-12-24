struct Entry_00000001405F7DF0
{
    void* pVtbl;                    // 0x00
    const char* szName;             // 0x08
};

struct Vector_00000001405F7DF0
{
    Entry_00000001405F7DF0** pData; // 0x00
    unsigned long long nCount;      // 0x08
};

struct Object_00000001405F7DF0
{
    char _unk0x00[0x58];
    Vector_00000001405F7DF0 tEntries;   // 0x58
};

struct Object_1405F8A90;
struct OwnedVector_1405F89D0;
Object_1405F8A90** sub_00000001405F89D0(OwnedVector_1405F89D0* pVector, Object_1405F8A90** ppWhere);   // 0x00000001405F89D0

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

__forceinline bool RemoveSame(Object_00000001405F7DF0* pObject, const Entry_00000001405F7DF0* pLike)
{
    Entry_00000001405F7DF0** ppEntry = pObject->tEntries.pData;
    Vector_00000001405F7DF0* pEntries = &pObject->tEntries;
    Entry_00000001405F7DF0** ppEnd = ppEntry + *(const unsigned long long volatile*)&pObject->tEntries.nCount;
    for (; ppEntry != ppEnd; ++ppEntry)
    {
        if (IsSameName((*ppEntry)->szName, pLike->szName))
        {
            sub_00000001405F89D0((OwnedVector_1405F89D0*)pEntries, (Object_1405F8A90**)ppEntry);
            return true;
        }
    }
    return false;
}

inline Entry_00000001405F7DF0* At(const Object_00000001405F7DF0* p, int n)
{
    if (n >= 0 && (unsigned int)n < p->tEntries.nCount)
        return p->tEntries.pData[n];
    return nullptr;
}

// Removes the first entry that has the same name as the entry at the given index; tells whether one was removed.
// 0x00000001405F7DF0
bool sub_00000001405F7DF0(Object_00000001405F7DF0* pObject, int nIndex)
{
    Entry_00000001405F7DF0* pEntry = At(pObject, nIndex);
    if (!pEntry)
        return false;
    return RemoveSame(pObject, pEntry);
}
