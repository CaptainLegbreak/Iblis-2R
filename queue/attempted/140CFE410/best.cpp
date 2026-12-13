// The ScreenSpaceCalibrationPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140CFE410
{
    EnumType_0000000140CFE410(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140CFE410();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_0000000141795CD0[];   // 0x0000000141795CD0
extern const char g_0000000141D35F30[];   // 0x0000000141D35F30
extern const char g_000000014179A010[];   // 0x000000014179A010

struct ScreenSpaceCalibrationPanel_0000000140CFE410 : EnumType_0000000140CFE410
{
    ScreenSpaceCalibrationPanel_0000000140CFE410() : EnumType_0000000140CFE410("ScreenSpaceCalibrationPanel", sub_0000000140665A70(g_0000000141795CD0), g_0000000141D35F30)
    {
        pVtbl = g_000000014179A010;
    }
    ~ScreenSpaceCalibrationPanel_0000000140CFE410()
    {
        pVtbl = g_000000014179A010;
    }
};

// 0x0000000140CFE410
EnumType_0000000140CFE410* sub_0000000140CFE410()
{
    static ScreenSpaceCalibrationPanel_0000000140CFE410 s_tType;
    return &s_tType;
}
