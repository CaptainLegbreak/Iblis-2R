// The MonsterHealthPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

void* sub_0000000140665A70(const char* szName);   // 0x0000000140665A70
extern const char g_000000014171DF28[];   // 0x0000000141795CD0
extern const char g_0000000141F6C848[];   // 0x0000000141F71498
extern const char g_000000014179BE88[];   // 0x000000014179BE88

struct MonsterHealthPanel_000000014019F5B0 : EnumType_000000014014D5A0
{
    MonsterHealthPanel_000000014019F5B0() : EnumType_000000014014D5A0("GammaCalibrationPanel", ((long long)sub_0000000140665A70((const char*)g_000000014171DF28)), g_0000000141F6C848)
    {
        pVtbl = g_000000014179BE88;
    }
    ~MonsterHealthPanel_000000014019F5B0()
    {
        pVtbl = g_000000014179BE88;
    }
};

// 0x0000000140D0E360
EnumType_000000014014D5A0* sub_0000000140D0E360()
{
    static MonsterHealthPanel_000000014019F5B0 s_tType;
    return &s_tType;
}
