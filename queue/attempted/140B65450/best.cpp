extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
typedef void (*sub_0000000140B65450_Fn)(void* pTarget, const void** ppValue);
struct sub_0000000140B65450_Hook
{
    sub_0000000140B65450_Fn pfn;
    void operator()(void* pTarget, const void** ppValue) const { sub_0000000140B65450_Fn f = pfn; f(pTarget, ppValue); }
};
extern sub_0000000140B65450_Hook g_0000000141D1CA48;   // 0x0000000141D1CA48

// 0x0000000140B65450
void sub_0000000140B65450(void* pTarget)
{
    const void* pValue = g_00000001415F6C40;
    g_0000000141D1CA48(pTarget, &pValue);
}
