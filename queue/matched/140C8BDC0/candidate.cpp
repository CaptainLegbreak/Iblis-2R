// The ProgressionVideoHelperWidget enum type: built on first use from its name, its descriptor's count and its entry table.
struct EnumType_0000000140C8BDC0
{
    EnumType_0000000140C8BDC0(const char* szName, long long nCount, const void* pEntries);   // 0x00000001405F5C60
    ~EnumType_0000000140C8BDC0();   // 0x00000001405F5EB0
    const void* pVtbl;
};

void* sub_00000001405F6130(const char* szName);   // 0x00000001405F6130
extern const char g_0000000141E82248[];   // 0x0000000141E82248
extern const char g_00000001416AEA78[];   // 0x00000001416AEA78

struct ProgressionVideoHelperWidget_0000000140C8BDC0 : EnumType_0000000140C8BDC0
{
    ProgressionVideoHelperWidget_0000000140C8BDC0() : EnumType_0000000140C8BDC0("LootFilterEquipmentPanel", ((long long)sub_00000001405F6130("LootFilterItemPanel")), g_0000000141E82248)
    {
        pVtbl = g_00000001416AEA78;
    }
    ~ProgressionVideoHelperWidget_0000000140C8BDC0()
    {
        pVtbl = g_00000001416AEA78;
    }
};

// 0x0000000140C8BDC0
EnumType_0000000140C8BDC0* sub_0000000140C8BDC0()
{
    static ProgressionVideoHelperWidget_0000000140C8BDC0 s_tType;
    return &s_tType;
}
