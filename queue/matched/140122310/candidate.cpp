// The ProgressionVideoHelperWidget enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nCount, const void* pEntries);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern const char g_0000000141E794D0[];   // 0x0000000141E794D0
extern const char g_0000000141630B98[];   // 0x0000000141630B98

struct ProgressionVideoHelperWidget_0000000140122310 : EnumType_0000000140122310
{
    ProgressionVideoHelperWidget_0000000140122310() : EnumType_0000000140122310("ProgressionVideoHelperWidget", ((long long)sub_00000001405F6130("Widget")), g_0000000141E794D0)
    {
        pVtbl = g_0000000141630B98;
    }
    ~ProgressionVideoHelperWidget_0000000140122310()
    {
        pVtbl = g_0000000141630B98;
    }
};

// 0x0000000140122310
EnumType_0000000140122310* sub_0000000140122310()
{
    static ProgressionVideoHelperWidget_0000000140122310 s_tType;
    return &s_tType;
}
