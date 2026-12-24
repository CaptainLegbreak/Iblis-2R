// The ImbueSocketWidget enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nCount, const void* pEntries);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern const char g_0000000141E7D708[];   // 0x0000000141E7D708
extern const char g_00000001416356A0[];   // 0x00000001416356A0

struct ImbueSocketWidget_00000001401B3C70 : EnumType_0000000140122310
{
    ImbueSocketWidget_00000001401B3C70() : EnumType_0000000140122310("ImbueSocketWidget", ((long long)sub_00000001405F6130("InventoryItemWidget")), g_0000000141E7D708)
    {
        pVtbl = g_00000001416356A0;
    }
    ~ImbueSocketWidget_00000001401B3C70()
    {
        pVtbl = g_00000001416356A0;
    }
};

// 0x00000001401B3C70
EnumType_0000000140122310* sub_00000001401B3C70()
{
    static ImbueSocketWidget_00000001401B3C70 s_tType;
    return &s_tType;
}
