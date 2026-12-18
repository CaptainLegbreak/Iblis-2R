// Online BVT step: asserts the "LobbyBackgroundPanel" widget exists and is shown (+0x51). Written from the
// disassembly.
#include "D2Assert.h"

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

struct sub_00000001402709C0_Widget
{
    char _unk0x00[0x51];
    bool bVisible;                                   // +0x51
};

sub_00000001402709C0_Widget* sub_0000000140846170(const char* szName);   // 0x0000000140846170
// iblis: differs takes the widget name and returns the widget here

// 0x00000001402709C0
void sub_00000001402709C0(void* pUnused)
{
    sub_00000001402709C0_Widget* pWidget = sub_0000000140846170("LobbyBackgroundPanel");
    if (!(pWidget && pWidget->bVisible))
    {
        if ([](...) -> bool
        {
#line 204 "D2Client\\src\\Game\\BVT\\ProcessOnlineBVT.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "\"We are not on the lobby screen when we expected to be\"", "Assertion Failed", "BC_ASSERT: lobbyBackgroundPanel && lobbyBackgroundPanel->GetVisible()" };
            return D2_ReportAssertMessage(&site, "We are not on the lobby screen when we expected to be");
        }())
            __debugbreak();
    }
}
