// Removes the first entry whose name equals the given text; tells whether one was removed.
struct Entry_00000001405F7D60
{
    void* pVtbl;                    // 0x00
    const char* szName;             // 0x08
};

struct Vector_00000001405F7D60
{
    Entry_00000001405F7D60** pData; // 0x00
    unsigned long long nCount;      // 0x08
};

struct Object_00000001405F7D60
{
    char _unk0x00[0x58];
    Vector_00000001405F7D60 tEntries;   // 0x58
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

// 0x00000001405F7D60
bool sub_00000001405F7D60(Object_00000001405F7D60* pObject, const char* szName)
{
    Vector_00000001405F7D60* pEntries = &pObject->tEntries;
    Entry_00000001405F7D60** ppEnd = pEntries->pData + pEntries->nCount;
    for (Entry_00000001405F7D60** ppEntry = pEntries->pData; ppEntry != ppEnd; ++ppEntry)
    {
        if (IsSameName((*ppEntry)->szName, szName))
        {
            sub_00000001405F89D0((OwnedVector_1405F89D0*)pEntries, (Object_1405F8A90**)ppEntry);
            return true;
        }
    }
    return false;
}
