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
int sub_00000001405D0BC0();   // 0x00000001405D0BC0

// Returns the type's info: its own index (the next number from the shared counter, taken once), the type id and an
// empty name.
// 0x00000001405C8F60
TypeInfo_1405C8F60 sub_00000001405C8F60()
{
    static int s_nIndex = g_0000000141F6C978++;
    const unsigned int nIndex = s_nIndex;
    const unsigned int nId = sub_00000001405D0BC0();
    return TypeInfo_1405C8F60(nIndex, nId, StringView_1405C8F60());
}
