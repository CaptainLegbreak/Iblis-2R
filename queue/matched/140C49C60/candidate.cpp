// The QuantityWarningAmounts enum type: built on first use from its name and its entry table, with no descriptor count.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nCount, const void* pEntries);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

extern const char g_0000000141C45420[];   // 0x0000000141C45420

// 0x0000000140C49C60
void sub_0000000140C49C60()
{
    static EnumType_0000000140122310 s_tType("QuantityWarningAmounts", 0, g_0000000141C45420);
}
