// pm_dx12::BundleCmdList::AliasCommandBuffer: not supported by bundle command lists (alias); returns the error result.
struct Result_0000000140A5D850
{
    void* pUnk0x00;
    void* pUnk0x08;
};

struct ErrorInfo_0000000140A5D850
{
    unsigned char nKind;
    unsigned char nFlag;
    int nValue;
};

struct BundleCmdList_0000000140A5D850
{
    Result_0000000140A5D850 sub_0000000140A15620(int nCode, const char* szWhere, ErrorInfo_0000000140A5D850 tInfo, const char* szWhat);   // 0x0000000140A15620
    Result_0000000140A5D850 AliasCommandBuffer();
};

// 0x0000000140A5D850
Result_0000000140A5D850 BundleCmdList_0000000140A5D850::AliasCommandBuffer()
{
    ErrorInfo_0000000140A5D850 tInfo;
    tInfo.nKind = 1;
    tInfo.nFlag = 0;
    tInfo.nValue = 0;
    return sub_0000000140A15620(2, "pm_dx12::BundleCmdList::AliasCommandBuffer", tInfo, "Unsupported API");
}
