// The DeleteCharacterModal enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140D3DE20
{
    EnumType_0000000140D3DE20(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140D3DE20();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014173CE18[];   // 0x000000014173CE18
extern const char g_0000000141F716A8[];   // 0x0000000141F716A8
extern const char g_000000014179E4C8[];   // 0x000000014179E4C8

struct DeleteCharacterModal_0000000140D3DE20 : EnumType_0000000140D3DE20
{
    DeleteCharacterModal_0000000140D3DE20() : EnumType_0000000140D3DE20("DeleteCharacterModal", sub_0000000140665A70(g_000000014173CE18), g_0000000141F716A8)
    {
        pVtbl = g_000000014179E4C8;
    }
    ~DeleteCharacterModal_0000000140D3DE20()
    {
        pVtbl = g_000000014179E4C8;
    }
};

// 0x0000000140D3DE20
EnumType_0000000140D3DE20* sub_0000000140D3DE20()
{
    static DeleteCharacterModal_0000000140D3DE20 s_tType;
    return &s_tType;
}
