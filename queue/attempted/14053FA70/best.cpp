// EnTT type_id<Type>() for a type without a name: its index from the shared counter, used for its id too.
struct StringView_1408359A0
{
    const char* szData;
    unsigned long long nLength;
};
struct TypeInfo_1408359A0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1408359A0 tName;     // 0x08
    TypeInfo_1408359A0() : nIndex(0), nId(0), tName() {}
    TypeInfo_1408359A0(unsigned int nIndexIn, unsigned int nIdIn, StringView_1408359A0 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
};
extern int g_0000000141F6C978;   // 0x0000000141F6C978

// type_seq<Type>: the type's index from the shared counter, taken on first use.
__forceinline unsigned int GetTypeIndex_14053FA70()
{
    static int s_nIndex = g_0000000141F6C978++;
    return s_nIndex;
}

// 0x000000014053FA70
TypeInfo_1408359A0 sub_000000014053FA70()
{
    const unsigned int nIndex = GetTypeIndex_14053FA70();
    StringView_1408359A0 tName = {};
    const unsigned int nId = GetTypeIndex_14053FA70();
    return TypeInfo_1408359A0(nIndex, nId, tName);
}
