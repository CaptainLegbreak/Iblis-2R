// The CharacterCreateContainerWidget enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140D553F0
{
    EnumType_0000000140D553F0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140D553F0();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171CB40[];   // 0x000000014171CB40
extern const char g_0000000141F717F8[];   // 0x0000000141F717F8
extern const char g_000000014179FAC0[];   // 0x000000014179FAC0

struct CharacterCreateContainerWidget_0000000140D553F0 : EnumType_0000000140D553F0
{
    CharacterCreateContainerWidget_0000000140D553F0() : EnumType_0000000140D553F0("CharacterCreateContainerWidget", sub_0000000140665A70(g_000000014171CB40), g_0000000141F717F8)
    {
        pVtbl = g_000000014179FAC0;
    }
    ~CharacterCreateContainerWidget_0000000140D553F0()
    {
        pVtbl = g_000000014179FAC0;
    }
};

// 0x0000000140D553F0
EnumType_0000000140D553F0* sub_0000000140D553F0()
{
    static CharacterCreateContainerWidget_0000000140D553F0 s_tType;
    return &s_tType;
}
