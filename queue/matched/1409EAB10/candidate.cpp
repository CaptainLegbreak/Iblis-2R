// pm_dx12::BundleCmdList::AliasCommandBuffer: not supported by bundle command lists (alias); returns the error result.
struct Result_00000001409EAB10
{
    void* pUnk0x00;
    void* pUnk0x08;
};

struct ErrorInfo_00000001409EAB10
{
    unsigned char nKind;
    unsigned char nFlag;
    int nValue;
};

struct BundleCmdList_00000001409EAB10
{
    Result_00000001409EAB10 sub_00000001409A2A10(int nCode, const char* szWhere, ErrorInfo_00000001409EAB10 tInfo, const char* szWhat);   // 0x00000001409A2A10
    Result_00000001409EAB10 AliasCommandBuffer();
};

// 0x00000001409EAB10
Result_00000001409EAB10 BundleCmdList_00000001409EAB10::AliasCommandBuffer()
{
    ErrorInfo_00000001409EAB10 tInfo;
    tInfo.nKind = 1;
    tInfo.nFlag = 0;
    tInfo.nValue = 0;
    return sub_00000001409A2A10(2, "pm_dx12::BundleCmdList::AliasCommandBuffer", tInfo, "Unsupported API");
}
