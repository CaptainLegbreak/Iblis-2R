// The GammaCalibrationPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140D0E360
{
    EnumType_0000000140D0E360(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140D0E360();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_0000000141795CD0[];   // 0x0000000141795CD0
extern const char g_0000000141F71498[];   // 0x0000000141F71498
extern const char g_000000014179BE88[];   // 0x000000014179BE88

struct GammaCalibrationPanel_0000000140D0E360 : EnumType_0000000140D0E360
{
    GammaCalibrationPanel_0000000140D0E360() : EnumType_0000000140D0E360("GammaCalibrationPanel", sub_0000000140665A70(g_0000000141795CD0), g_0000000141F71498)
    {
        pVtbl = g_000000014179BE88;
    }
    ~GammaCalibrationPanel_0000000140D0E360()
    {
        pVtbl = g_000000014179BE88;
    }
};

// 0x0000000140D0E360
EnumType_0000000140D0E360* sub_0000000140D0E360()
{
    static GammaCalibrationPanel_0000000140D0E360 s_tType;
    return &s_tType;
}
