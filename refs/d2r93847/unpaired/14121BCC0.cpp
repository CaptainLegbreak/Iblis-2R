// Storm MemoryMonitor (rad_implementation.cpp): the RAD memory hook's pointer assert, BC_ASSERT(b != 0) with the
// message passed through to the templated reporter 0x14082DD40. Written from the disassembly.

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool sub_000000014082DD40(D2DetailedAssertSite* pSite, const char* const& szMessage);   // 0x000000014082DD40

// 0x000000014121BCC0
void sub_000000014121BCC0(void* b, const char* msg)
{
    if (!(b != 0))
    {
        if ([&](...) -> bool {
#line 230 "Storm\\Os\\src\\Memory\\MemoryMonitor\\rad_implementation.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "msg", "Assertion Failed", "BC_ASSERT: b != 0" };
            return sub_000000014082DD40(&site, msg); }())
            __debugbreak();
    }
}
