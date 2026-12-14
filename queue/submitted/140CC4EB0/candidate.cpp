// The QuantityWarningAmounts enum type: built on first use from its name and its entry table, with no descriptor count.
struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

extern const char g_0000000141D343A0[];   // 0x0000000141D343A0

// 0x0000000140CC4EB0
void sub_0000000140CC4EB0()
{
    static EnumType_000000014014D5A0 s_tType("QuantityWarningAmounts", 0, g_0000000141D343A0);
}
