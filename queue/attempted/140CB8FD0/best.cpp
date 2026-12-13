// The ChronicleSetsListPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140CB8FD0
{
    EnumType_0000000140CB8FD0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140CB8FD0();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_0000000141794DB0[];   // 0x0000000141794DB0
extern const char g_0000000141F70F88[];   // 0x0000000141F70F88
extern const char g_0000000141794EF8[];   // 0x0000000141794EF8

struct ChronicleSetsListPanel_0000000140CB8FD0 : EnumType_0000000140CB8FD0
{
    ChronicleSetsListPanel_0000000140CB8FD0() : EnumType_0000000140CB8FD0("ChronicleSetsListPanel", sub_0000000140665A70(g_0000000141794DB0), g_0000000141F70F88)
    {
        pVtbl = g_0000000141794EF8;
    }
    ~ChronicleSetsListPanel_0000000140CB8FD0()
    {
        pVtbl = g_0000000141794EF8;
    }
};

// 0x0000000140CB8FD0
EnumType_0000000140CB8FD0* sub_0000000140CB8FD0()
{
    static ChronicleSetsListPanel_0000000140CB8FD0 s_tType;
    return &s_tType;
}
