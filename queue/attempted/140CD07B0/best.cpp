// The ChronicleCategoryListItem enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140CD07B0
{
    EnumType_0000000140CD07B0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140CD07B0();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014173F878[];   // 0x000000014173F878
extern const char g_0000000141F71198[];   // 0x0000000141F71198
extern const char g_00000001417971F8[];   // 0x00000001417971F8

struct ChronicleCategoryListItem_0000000140CD07B0 : EnumType_0000000140CD07B0
{
    ChronicleCategoryListItem_0000000140CD07B0() : EnumType_0000000140CD07B0("ChronicleCategoryListItem", sub_0000000140665A70(g_000000014173F878), g_0000000141F71198)
    {
        pVtbl = g_00000001417971F8;
    }
    ~ChronicleCategoryListItem_0000000140CD07B0()
    {
        pVtbl = g_00000001417971F8;
    }
};

// 0x0000000140CD07B0
EnumType_0000000140CD07B0* sub_0000000140CD07B0()
{
    static ChronicleCategoryListItem_0000000140CD07B0 s_tType;
    return &s_tType;
}
