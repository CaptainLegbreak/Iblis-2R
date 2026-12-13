// The ControllerCursorBoundsWidget enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140D09510
{
    EnumType_0000000140D09510(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140D09510();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014171CB40[];   // 0x000000014171CB40
extern const char g_0000000141F713D8[];   // 0x0000000141F713D8
extern const char g_000000014179B2A0[];   // 0x000000014179B2A0

struct ControllerCursorBoundsWidget_0000000140D09510 : EnumType_0000000140D09510
{
    ControllerCursorBoundsWidget_0000000140D09510() : EnumType_0000000140D09510("ControllerCursorBoundsWidget", sub_0000000140665A70(g_000000014171CB40), g_0000000141F713D8)
    {
        pVtbl = g_000000014179B2A0;
    }
    ~ControllerCursorBoundsWidget_0000000140D09510()
    {
        pVtbl = g_000000014179B2A0;
    }
};

// 0x0000000140D09510
EnumType_0000000140D09510* sub_0000000140D09510()
{
    static ControllerCursorBoundsWidget_0000000140D09510 s_tType;
    return &s_tType;
}
