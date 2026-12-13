// The ColorBlindCalibrationPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140CC2B20
{
    EnumType_0000000140CC2B20(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140CC2B20();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_0000000141795CD0[];   // 0x0000000141795CD0
extern const char g_0000000141F71048[];   // 0x0000000141F71048
extern const char g_0000000141795D88[];   // 0x0000000141795D88

struct ColorBlindCalibrationPanel_0000000140CC2B20 : EnumType_0000000140CC2B20
{
    ColorBlindCalibrationPanel_0000000140CC2B20() : EnumType_0000000140CC2B20("ColorBlindCalibrationPanel", sub_0000000140665A70(g_0000000141795CD0), g_0000000141F71048)
    {
        pVtbl = g_0000000141795D88;
    }
    ~ColorBlindCalibrationPanel_0000000140CC2B20()
    {
        pVtbl = g_0000000141795D88;
    }
};

// 0x0000000140CC2B20
EnumType_0000000140CC2B20* sub_0000000140CC2B20()
{
    static ColorBlindCalibrationPanel_0000000140CC2B20 s_tType;
    return &s_tType;
}
