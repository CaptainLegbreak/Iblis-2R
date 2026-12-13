// The FocusableListContainerWidget enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140D14110
{
    EnumType_0000000140D14110(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140D14110();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_00000001417215E0[];   // 0x00000001417215E0
extern const char g_0000000141F71558[];   // 0x0000000141F71558
extern const char g_000000014179C948[];   // 0x000000014179C948

struct FocusableListContainerWidget_0000000140D14110 : EnumType_0000000140D14110
{
    FocusableListContainerWidget_0000000140D14110() : EnumType_0000000140D14110("FocusableListContainerWidget", sub_0000000140665A70(g_00000001417215E0), g_0000000141F71558)
    {
        pVtbl = g_000000014179C948;
    }
    ~FocusableListContainerWidget_0000000140D14110()
    {
        pVtbl = g_000000014179C948;
    }
};

// 0x0000000140D14110
EnumType_0000000140D14110* sub_0000000140D14110()
{
    static FocusableListContainerWidget_0000000140D14110 s_tType;
    return &s_tType;
}
