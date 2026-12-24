// iblis: std:c++17
// Setting initialization follows the verified neighboring setting accessors.
struct Function_140098DE0 {
    const void* pVtbl;
    unsigned long long nCapture, n10, n18, n20;
    explicit Function_140098DE0(const void* pTable) : pVtbl(pTable) {}
};
extern void* g_0000000141633448[]; // 0x0000000141633448
extern const char g_0000000141633478[]; // 0x0000000141633478
struct Setting_0000000140093760 {
    const void* pVtbl;
    char pad[0x138];
    Setting_0000000140093760(const char*, const Function_140098DE0&); // 0x00000001400933B0
    // iblis: differs const reference models the large by-value callable ABI without an unnecessary temporary copy.
    ~Setting_0000000140093760(); // 0x00000001400934B0
};
struct DataSharingSetting_0000000140093760 : Setting_0000000140093760 {
    DataSharingSetting_0000000140093760() : Setting_0000000140093760("Data Sharing Opt In",Function_140098DE0(g_0000000141633448)) { pVtbl=g_0000000141633478; }
};
// 0x0000000140098DE0
DataSharingSetting_0000000140093760* sub_0000000140098DE0()
{
    static DataSharingSetting_0000000140093760 s_setting;
    return &s_setting;
}
