// The ImbueItemsPanel enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nCount, const void* pEntries);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern const char g_0000000141E7D5F8[];   // 0x0000000141E7D5F8
extern const char g_0000000141632988[];   // 0x0000000141632988

struct ImbueItemsPanel_0000000140165150 : EnumType_0000000140122310
{
    ImbueItemsPanel_0000000140165150() : EnumType_0000000140122310("ImbueItemsPanel", ((long long)sub_00000001405F6130("Panel")), g_0000000141E7D5F8)
    {
        pVtbl = g_0000000141632988;
    }
    ~ImbueItemsPanel_0000000140165150()
    {
        pVtbl = g_0000000141632988;
    }
};

// 0x0000000140165150
EnumType_0000000140122310* sub_0000000140165150()
{
    static ImbueItemsPanel_0000000140165150 s_tType;
    return &s_tType;
}
