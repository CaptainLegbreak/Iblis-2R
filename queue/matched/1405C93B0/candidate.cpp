struct StringView_1405C93B0
{
    const char* szData;
    unsigned long long nLength;

    StringView_1405C93B0() : szData(nullptr), nLength(0) {}
};

// A type's index, id and name (empty here).
struct TypeInfo_1405C93B0
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1405C93B0 tName;     // 0x08

    TypeInfo_1405C93B0(unsigned int nIndexIn, unsigned int nIdIn, StringView_1405C93B0 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
};

extern int g_0000000141F6C978;   // 0x0000000141F6C978
int sub_00000001405D0B60();   // 0x00000001405D0B60

// Returns the type's info: its own index (the next number from the shared counter, taken once), the type id and an
// empty name.
// 0x00000001405C93B0
TypeInfo_1405C93B0 sub_00000001405C93B0()
{
    static int s_nIndex = g_0000000141F6C978++;
    const unsigned int nIndex = s_nIndex;
    const unsigned int nId = sub_00000001405D0B60();
    return TypeInfo_1405C93B0(nIndex, nId, StringView_1405C93B0());
}
