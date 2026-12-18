// CASC (process.win32.cpp): the current process id, BC_ASSERT(pid > 0). Written from the disassembly.

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite);   // 0x0000000140075FF0
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentProcessId();

// 0x00000001411C6040
unsigned long sub_00000001411C6040()
{
    const unsigned long pid = GetCurrentProcessId();
    if (!(pid > 0))
    {
        if ([](...) -> bool {
#line 25 "package_cache\\casc\\1.4.28\\src\\process\\process.win32.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: pid > 0" };
            return D2_ReportDetailedAssert(&site); }())
            __debugbreak();
    }

    return pid;
}
