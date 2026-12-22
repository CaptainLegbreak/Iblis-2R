// Removes the first entry whose name equals the given text; tells whether one was removed.
struct Entry_00000001406676A0
{
    void* pVtbl;                    // 0x00
    const char* szName;             // 0x08
};

struct Vector_00000001406676A0
{
    Entry_00000001406676A0** pData; // 0x00
    unsigned long long nCount;      // 0x08
};

struct Object_00000001406676A0
{
    char _unk0x00[0x58];
    Vector_00000001406676A0 tEntries;   // 0x58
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

// 0x00000001406676A0
bool sub_00000001406676A0(Object_00000001406676A0* pObject, const char* szName)
{
    Vector_00000001406676A0* pEntries = &pObject->tEntries;
    Entry_00000001406676A0** ppEnd = pEntries->pData + pEntries->nCount;
    for (Entry_00000001406676A0** ppEntry = pEntries->pData; ppEntry != ppEnd; ++ppEntry)
    {
        if (IsSameName((*ppEntry)->szName, szName))
        {
            sub_0000000140668310((OwnedVector_140668310*)pEntries, (Object_1406683D0**)ppEntry);
            return true;
        }
    }
    return false;
}
