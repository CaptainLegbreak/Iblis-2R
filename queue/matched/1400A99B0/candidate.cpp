// iblis: std:c++17
// Setting initialization follows the verified neighboring setting accessors.
struct Function_1400A99B0 {
    const void* pVtbl;
    unsigned long long nCapture, n10, n18, n20;
    explicit Function_1400A99B0(const void* pTable) : pVtbl(pTable) {}
};
extern void* g_000000014171F628[]; // 0x000000014171F628
extern const char g_000000014171F658[]; // 0x000000014171F658
struct Setting_00000001400A4060 {
    const void* pVtbl;
    char pad[0x138];
    Setting_00000001400A4060(const char*, const Function_1400A99B0&); // 0x00000001400A3CB0
    // iblis: differs const reference models the large by-value callable ABI without an unnecessary temporary copy.
    ~Setting_00000001400A4060(); // 0x00000001400A3DB0
};
struct DataSharingSetting_00000001400A4060 : Setting_00000001400A4060 {
    DataSharingSetting_00000001400A4060() : Setting_00000001400A4060("Data Sharing Opt In",Function_1400A99B0(g_000000014171F628)) { pVtbl=g_000000014171F658; }
};
// 0x00000001400A99B0
DataSharingSetting_00000001400A4060* sub_00000001400A99B0()
{
    static DataSharingSetting_00000001400A4060 s_setting;
    return &s_setting;
}
