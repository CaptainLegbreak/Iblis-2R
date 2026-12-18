// The UI system's property store singleton 0x1434401A0, asserting (with a message) that the UI system has been
// initialised. Written from the disassembly.
struct Unk_14010F420_UI;

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};
bool D2_ReportAssertMessage(D2DetailedAssertSite* pSite, const char* szFormat, ...);   // 0x0000000140078E50
// iblis: differs an assert with a message carries the detailed five-field record, not D2AssertSite

extern Unk_14010F420_UI* g_00000001434401A0;   // 0x00000001434401A0

// 0x00000001408461C0
Unk_14010F420_UI* sub_00000001408461C0()
{
    if (!g_00000001434401A0)
    {
        if ([](...) -> bool
        {
#line 860 "D2UI\\src\\UISystem.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "\"Accessing property store before UI system has initialized.\"", "Assertion Failed", "BC_ASSERT: s_propertyStore" };
            return D2_ReportAssertMessage(&site, "Accessing property store before UI system has initialized.");
        }())
            __debugbreak();
    }

    return g_00000001434401A0;
}
