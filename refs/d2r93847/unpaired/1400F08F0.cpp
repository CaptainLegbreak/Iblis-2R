// bc/sort.h (line 67): the checked comparison bc's sort uses: comp(x, y), and when it holds, asserts the ordering
// is strict weak (!comp(y, x)). The predicate (an 8-byte lambda, operator() at 0x1400F10D0) comes by value; the
// elements are pointers.

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportAssertMessage(D2DetailedAssertSite* pSite, const char* szFormat, ...);   // 0x0000000140078E50
// iblis: differs a verification site carries the BC_VERIFY details: the detailed five-field record, not D2AssertSite

struct sub_00000001400F08F0_Predicate
{
    void* pCapture;
};

// The predicate lambda's operator(), declared as a function on the closure (match.py would pair a second
// `operator()` marker with the assert lambda's).
bool sub_00000001400F10D0(const sub_00000001400F08F0_Predicate* pComp, void* pLeft, void* pRight);   // 0x00000001400F10D0

// 0x00000001400F08F0
bool sub_00000001400F08F0(sub_00000001400F08F0_Predicate comp, void* const& x, void* const& y)
{
    if (sub_00000001400F10D0(&comp, x, y))
    {
        if (sub_00000001400F10D0(&comp, y, x))
        {
            if ([](...) -> bool
                {
#line 67 "package_cache\\bc\\0.13.9\\include\\bc\\sort.h"
                    static D2DetailedAssertSite site = { __FILE__, __LINE__, "\"Not a valid strict weak ordering\"", "Assertion Failed", "BC_ASSERT: !comp(y, x)" };
                    return D2_ReportAssertMessage(&site, "Not a valid strict weak ordering");
                }())
                __debugbreak();
        }
        return true;
    }
    return false;
}
