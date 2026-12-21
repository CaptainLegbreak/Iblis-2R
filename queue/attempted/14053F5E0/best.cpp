extern int g_0000000141F6C978;   // 0x0000000141F6C978

struct StringView_140548580
{
    const char* szData;
    unsigned long long nLength;
    constexpr StringView_140548580() : szData(nullptr), nLength(0) {}
};
struct TypeInfo_140548580
{
    unsigned int nIndex;            // 0x00
    unsigned int nId;               // 0x04
    StringView_140548580 tName;     // 0x08
    __forceinline TypeInfo_140548580(unsigned int a, unsigned int b, StringView_140548580 c) : nIndex(a), nId(b), tName(c) {}
};

__forceinline int GetTypeId_14053F5E0()
{
    static int s_nId = g_0000000141F6C978++;
    return s_nId;
}

// 0x000000014053F5E0
TypeInfo_140548580 sub_000000014053F5E0()
{
    TypeInfo_140548580 t{ (unsigned)GetTypeId_14053F5E0(), (unsigned)GetTypeId_14053F5E0(), StringView_140548580() };
    return t;
}
