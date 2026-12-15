struct StringView_1408B4D50
{
    const char* szData;
    unsigned long long nLength;

    StringView_1408B4D50() : szData(nullptr), nLength(0) {}
};

// A type's index, id and name (empty here).
struct TypeInfo_1408B4D50
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_1408B4D50 tName;     // 0x08

    TypeInfo_1408B4D50(unsigned int nIndexIn, unsigned int nIdIn, StringView_1408B4D50 tNameIn)
        : nIndex(nIndexIn), nId(nIdIn), tName(tNameIn) {}
};

extern int g_0000000141F6C978;   // 0x0000000141F6C978
int sub_00000001408B55E0();   // 0x00000001408B55E0

// Returns the type's info: its own index (the next number from the shared counter, taken once), the type id and an
// empty name.
// 0x00000001408B4D50
TypeInfo_1408B4D50 sub_00000001408B4D50()
{
    static int s_nIndex = g_0000000141F6C978++;
    const unsigned int nIndex = s_nIndex;
    const unsigned int nId = sub_00000001408B55E0();
    return TypeInfo_1408B4D50(nIndex, nId, StringView_1408B4D50());
}
