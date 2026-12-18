// D2R-only: an unconditional assert that reports the message it is given, then returns false.

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
    int nFlags;
};

extern "C" unsigned int _tls_index;   // 0x00000001435B44C8

bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite);   // 0x0000000140075FF0

// 0x0000000141231820
bool sub_0000000141231820(const char* szMessage)
{
    if ([&szMessage](...) -> bool
    {
#line 6 "package_cache\\bc\\0.13.9\\src\\span.cpp"
        static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", szMessage, 1 };
        return D2_ReportDetailedAssert(&site);
    }())
        __debugbreak();
    return false;
}
