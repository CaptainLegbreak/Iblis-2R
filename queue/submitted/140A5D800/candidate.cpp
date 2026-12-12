// pm_dx12::BundleCmdList::GeneratePatch: not supported by bundle command lists; returns the error result.
struct Result_0000000140A5D800
{
    void* pUnk0x00;
    void* pUnk0x08;
};

struct ErrorInfo_0000000140A5D800
{
    unsigned char nKind;
    unsigned char nFlag;
    int nValue;
};

struct BundleCmdList_0000000140A5D800
{
    Result_0000000140A5D800 sub_0000000140A15620(int nCode, const char* szWhere, ErrorInfo_0000000140A5D800 tInfo, const char* szWhat);   // 0x0000000140A15620
    Result_0000000140A5D800 GeneratePatch();
};

// 0x0000000140A5D800
Result_0000000140A5D800 BundleCmdList_0000000140A5D800::GeneratePatch()
{
    ErrorInfo_0000000140A5D800 tInfo;
    tInfo.nKind = 1;
    tInfo.nFlag = 0;
    tInfo.nValue = 0;
    return sub_0000000140A15620(2, "pm_dx12::BundleCmdList::GeneratePatch", tInfo, "Unsupported API");
}
