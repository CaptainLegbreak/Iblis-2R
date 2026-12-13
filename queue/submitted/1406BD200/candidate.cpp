// The FocusRedirector enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_00000001406BD200
{
    EnumType_00000001406BD200(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_00000001406BD200();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_00000001417215E0[];   // 0x00000001417215E0
extern const char g_0000000141F6F1B8[];   // 0x0000000141F6F1B8
extern const char g_00000001417459D0[];   // 0x00000001417459D0

struct FocusRedirector_00000001406BD200 : EnumType_00000001406BD200
{
    FocusRedirector_00000001406BD200() : EnumType_00000001406BD200("FocusRedirector", sub_0000000140665A70(g_00000001417215E0), g_0000000141F6F1B8)
    {
        pVtbl = g_00000001417459D0;
    }
    ~FocusRedirector_00000001406BD200()
    {
        pVtbl = g_00000001417459D0;
    }
};

// 0x00000001406BD200
EnumType_00000001406BD200* sub_00000001406BD200()
{
    static FocusRedirector_00000001406BD200 s_tType;
    return &s_tType;
}
