// The FocusLink enum type: built on first use from its name and its entry table, with no descriptor count.
struct EnumType_0000000140122310
{
    EnumType_0000000140122310(const char* szName, long long nCount, const void* pEntries);   // 0x00000001405F5C60
    ~EnumType_0000000140122310();   // 0x00000001405F5EB0
    const void* pVtbl;
};

extern const char g_0000000141C3D420[];   // 0x0000000141C3D420

// 0x00000001405EC990
void sub_00000001405EC990()
{
    static EnumType_0000000140122310 s_tType("FocusLink", 0, g_0000000141C3D420);
}
