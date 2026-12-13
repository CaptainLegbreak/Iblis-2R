// The AutocompleteInputTextBoxWidget enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140680B60
{
    EnumType_0000000140680B60(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_0000000140680B60();   // 0x00000001406657F0
    const void* pVtbl;
};

long long sub_0000000140665A70(const void* pDescriptor);   // 0x0000000140665A70
extern const char g_000000014173FC40[];   // 0x000000014173FC40
extern const char g_0000000141F6F0C8[];   // 0x0000000141F6F0C8
extern const char g_000000014173FE98[];   // 0x000000014173FE98

struct AutocompleteInputTextBoxWidget_0000000140680B60 : EnumType_0000000140680B60
{
    AutocompleteInputTextBoxWidget_0000000140680B60() : EnumType_0000000140680B60("AutocompleteInputTextBoxWidget", sub_0000000140665A70(g_000000014173FC40), g_0000000141F6F0C8)
    {
        pVtbl = g_000000014173FE98;
    }
    ~AutocompleteInputTextBoxWidget_0000000140680B60()
    {
        pVtbl = g_000000014173FE98;
    }
};

// 0x0000000140680B60
EnumType_0000000140680B60* sub_0000000140680B60()
{
    static AutocompleteInputTextBoxWidget_0000000140680B60 s_tType;
    return &s_tType;
}
