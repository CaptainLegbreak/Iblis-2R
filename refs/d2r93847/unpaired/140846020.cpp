// The member at +0xD0 of the UI system's panel manager 0x143440170, asserting (with a message) that the UI system
// has been initialised (UISystem.cpp line 854).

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

struct D2UIManagerStrc;

struct D2Global143440170Strc
{
    char _unk0x00[0xD0];
    D2UIManagerStrc* pD0;                            // +0xD0
};

extern D2Global143440170Strc* g_0000000143440170;   // 0x0000000143440170

// 0x0000000140846020
D2UIManagerStrc* sub_0000000140846020()
{
    if (!g_0000000143440170)
    {
        if ([](...) -> bool
        {
#line 854 "D2UI\\src\\UISystem.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "\"Accessing property store before UI system has initialized.\"", "Assertion Failed", "BC_ASSERT: s_panelManager" };
            return D2_ReportAssertMessage(&site, "Accessing property store before UI system has initialized.");
        }())
            __debugbreak();
    }

    return g_0000000143440170->pD0;
}
