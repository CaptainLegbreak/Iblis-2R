// The MonsterHealthPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nCount, const void* pEntries);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern const char g_0000000141C41B30[];   // 0x0000000141C41B30
extern const char g_0000000141657948[];   // 0x0000000141657948

struct MonsterHealthPanel_00000001401640B0 : EnumType_0000000140122310
{
    MonsterHealthPanel_00000001401640B0() : EnumType_0000000140122310("ContextMenu", ((long long)sub_00000001405F6130("Modal")), g_0000000141C41B30)
    {
        pVtbl = g_0000000141657948;
    }
    ~MonsterHealthPanel_00000001401640B0()
    {
        pVtbl = g_0000000141657948;
    }
};

// 0x000000014063C900
EnumType_0000000140122310* sub_000000014063C900()
{
    static MonsterHealthPanel_00000001401640B0 s_tType;
    return &s_tType;
}
