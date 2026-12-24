struct StringView_14055A3B0
{
    const char* szData;
    unsigned long long nLength;

    StringView_14055A3B0() : szData(nullptr), nLength(0) {}
};

// A type's index, id and name (empty here).
struct TypeInfo_14055A3B0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_14055A3B0 tName;     // 0x08

    TypeInfo_14055A3B0(unsigned int nIndexIn, unsigned int nIdIn, StringView_14055A3B0 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
};

extern int g_0000000141E7D6F4;   // 0x0000000141E7D6F4

// The type's sequence number: the first call takes the next number from the shared counter.
__forceinline int TypeSeq_14055AD50()
{
    static int s_nId = g_0000000141E7D6F4++;
    return s_nId;
}

// Returns the type's info: its index and id, which are the same sequence number here, and an empty name.
// 0x000000014055AD50
TypeInfo_14055A3B0 sub_000000014055AD50()
{
    const unsigned int nIndex = TypeSeq_14055AD50();
    const unsigned int nId = TypeSeq_14055AD50();
    return TypeInfo_14055A3B0(nIndex, nId, StringView_14055A3B0());
}
