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
int sub_0000000140562010();   // 0x0000000140562010

// Returns the type's info: its own index (the next number from the shared counter, taken once), the type id and an
// empty name.
// 0x000000014055A3B0
TypeInfo_14055A3B0 sub_000000014055A3B0()
{
    static int s_nIndex = g_0000000141E7D6F4++;
    const unsigned int nIndex = s_nIndex;
    const unsigned int nId = sub_0000000140562010();
    return TypeInfo_14055A3B0(nIndex, nId, StringView_14055A3B0());
}
