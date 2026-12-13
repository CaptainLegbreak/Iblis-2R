// The HirelingSkillIconWidget enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140CB92B0
{
    EnumType_0000000140CB92B0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140CB92B0();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_00000001417215E0[];   // 0x00000001417215E0
extern const char g_0000000141D33B60[];   // 0x0000000141D33B60
extern const char g_0000000141794F70[];   // 0x0000000141794F70

struct HirelingSkillIconWidget_0000000140CB92B0 : EnumType_0000000140CB92B0
{
    HirelingSkillIconWidget_0000000140CB92B0() : EnumType_0000000140CB92B0("HirelingSkillIconWidget", sub_0000000140665A70(g_00000001417215E0), g_0000000141D33B60)
    {
        pVtbl = g_0000000141794F70;
    }
    ~HirelingSkillIconWidget_0000000140CB92B0()
    {
        pVtbl = g_0000000141794F70;
    }
};

// 0x0000000140CB92B0
EnumType_0000000140CB92B0* sub_0000000140CB92B0()
{
    static HirelingSkillIconWidget_0000000140CB92B0 s_tType;
    return &s_tType;
}
