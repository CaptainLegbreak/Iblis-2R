// D2Prism (D2PrismUI.cpp): runs 0x14079B8C0 with true, then BC_ASSERT(s_loadedSpriteAssetPool.IsEmpty()) on the
// pool count 0x143420F28. Written from the disassembly.

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite);   // 0x0000000140075FF0
void sub_000000014079B8C0(bool bValue);   // 0x000000014079B8C0
extern volatile int g_0000000143420F28;   // 0x0000000143420F28

// 0x000000014079E2E0
void sub_000000014079E2E0()
{
    sub_000000014079B8C0(true);
    if (!(g_0000000143420F28 == 0))
    {
        if ([](...) -> bool {
#line 230 "D2Prism\\src\\D2PrismUI.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: s_loadedSpriteAssetPool.IsEmpty()" };
            return D2_ReportDetailedAssert(&site); }())
            __debugbreak();
    }
}
