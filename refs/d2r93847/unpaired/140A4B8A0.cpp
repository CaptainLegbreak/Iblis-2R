// Logs "Corrupt layergraph compile cache, cannot load." (level 3, category 0x1427D9E98) and returns an empty
// result. Written from the disassembly as a function with an explicit result pointer.

extern int g_00000001427D9E98;   // 0x00000001427D9E98
void sub_0000000140A3D710(int nLevel, int nCategory, const char* szMessage);   // 0x0000000140A3D710

struct sub_0000000140A4B8A0_Result
{
    void* pValue;                                    // +0x00
};

// 0x0000000140A4B8A0
sub_0000000140A4B8A0_Result* sub_0000000140A4B8A0(sub_0000000140A4B8A0_Result* pResult)
{
    sub_0000000140A3D710(3, g_00000001427D9E98, "Corrupt layergraph compile cache, cannot load.");
    pResult->pValue = nullptr;
    return pResult;
}
