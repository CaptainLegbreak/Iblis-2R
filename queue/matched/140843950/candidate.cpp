struct StringView_140843950
{
    const char* szData;
    unsigned long long nLength;

    StringView_140843950() : szData(nullptr), nLength(0) {}
};

// A type's index, id and name (empty here).
struct TypeInfo_140843950
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140843950 tName;     // 0x08

    TypeInfo_140843950(unsigned int nIndexIn, unsigned int nIdIn, StringView_140843950 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
};

extern int g_0000000141E7D6F4;   // 0x0000000141E7D6F4
int sub_00000001408441E0();   // 0x00000001408441E0

// Returns the type's info: its own index (the next number from the shared counter, taken once), the type id and an
// empty name.
// 0x0000000140843950
TypeInfo_140843950 sub_0000000140843950()
{
    static int s_nIndex = g_0000000141E7D6F4++;
    const unsigned int nIndex = s_nIndex;
    const unsigned int nId = sub_00000001408441E0();
    return TypeInfo_140843950(nIndex, nId, StringView_140843950());
}
