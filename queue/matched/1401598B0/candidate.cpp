// The YouDiedModal enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nCount, const void* pEntries);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern const char g_0000000141E7D598[];   // 0x0000000141E7D598
extern const char g_00000001416323B0[];   // 0x00000001416323B0

struct YouDiedModal_00000001401598B0 : EnumType_0000000140122310
{
    YouDiedModal_00000001401598B0() : EnumType_0000000140122310("YouDiedModal", ((long long)sub_00000001405F6130("Modal")), g_0000000141E7D598)
    {
        pVtbl = g_00000001416323B0;
    }
    ~YouDiedModal_00000001401598B0()
    {
        pVtbl = g_00000001416323B0;
    }
};

// 0x00000001401598B0
EnumType_0000000140122310* sub_00000001401598B0()
{
    static YouDiedModal_00000001401598B0 s_tType;
    return &s_tType;
}
