struct StringView_1405C8F60
{
    const char* szData;
    unsigned long long nLength;

    StringView_1405C8F60() : szData(nullptr), nLength(0) {}
};

// A type's index, id and name (empty here).
struct TypeInfo_1405C8F60
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1405C8F60 tName;     // 0x08

    TypeInfo_1405C8F60(unsigned int nIndexIn, unsigned int nIdIn, StringView_1405C8F60 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
};

extern int g_0000000141F6C978;   // 0x0000000141F6C978

// The type's sequence number: the first call takes the next number from the shared counter.
__forceinline int TypeSeq_1405C2330()
{
    static int s_nId = g_0000000141F6C978++;
    return s_nId;
}

// Returns the type's info: its index and id, which are the same sequence number here, and an empty name.
// 0x00000001405C2330
TypeInfo_1405C8F60 sub_00000001405C2330()
{
    const unsigned int nIndex = TypeSeq_1405C2330();
    const unsigned int nId = TypeSeq_1405C2330();
    return TypeInfo_1405C8F60(nIndex, nId, StringView_1405C8F60());
}
