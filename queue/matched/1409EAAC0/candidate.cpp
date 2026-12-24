// pm_dx12::BundleCmdList::GeneratePatch: not supported by bundle command lists; returns the error result.
struct Result_00000001409EAAC0
{
    void* pUnk0x00;
    void* pUnk0x08;
};

struct ErrorInfo_00000001409EAAC0
{
    unsigned char nKind;
    unsigned char nFlag;
    int nValue;
};

struct BundleCmdList_00000001409EAAC0
{
    Result_00000001409EAAC0 sub_00000001409A2A10(int nCode, const char* szWhere, ErrorInfo_00000001409EAAC0 tInfo, const char* szWhat);   // 0x00000001409A2A10
    Result_00000001409EAAC0 GeneratePatch();
};

// 0x00000001409EAAC0
Result_00000001409EAAC0 BundleCmdList_00000001409EAAC0::GeneratePatch()
{
    ErrorInfo_00000001409EAAC0 tInfo;
    tInfo.nKind = 1;
    tInfo.nFlag = 0;
    tInfo.nValue = 0;
    return sub_00000001409A2A10(2, "pm_dx12::BundleCmdList::GeneratePatch", tInfo, "Unsupported API");
}
