// The ControllerReconnectPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140D06460
{
    EnumType_0000000140D06460(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140D06460();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171E3B4[];   // 0x000000014171E3B4
extern const char g_0000000141F71378[];   // 0x0000000141F71378
extern const char g_000000014179AD48[];   // 0x000000014179AD48

struct ControllerReconnectPanel_0000000140D06460 : EnumType_0000000140D06460
{
    ControllerReconnectPanel_0000000140D06460() : EnumType_0000000140D06460("ControllerReconnectPanel", sub_0000000140665A70(g_000000014171E3B4), g_0000000141F71378)
    {
        pVtbl = g_000000014179AD48;
    }
    ~ControllerReconnectPanel_0000000140D06460()
    {
        pVtbl = g_000000014179AD48;
    }
};

// 0x0000000140D06460
EnumType_0000000140D06460* sub_0000000140D06460()
{
    static ControllerReconnectPanel_0000000140D06460 s_tType;
    return &s_tType;
}
