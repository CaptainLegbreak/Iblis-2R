// D2Launch (FrontEndCharacter.cpp): whether the character fetch succeeded (0x1432EF899), with
// BC_ASSERT(!IsFetchingCharacters()) and its message first. Written from the disassembly.

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

bool D2_ReportAssertMessage(D2DetailedAssertSite* pSite, const char* szFormat, ...);   // 0x0000000140078E50
// iblis: differs an assert with a message carries the BC_ASSERT details: the detailed five-field record, not D2AssertSite

extern bool g_00000001432EF898;   // 0x00000001432EF898
extern bool g_00000001432EF899;   // 0x00000001432EF899

// 0x00000001405FEFE0
bool sub_00000001405FEFE0()
{
    if (g_00000001432EF898)
    {
        if ([](...) -> bool {
#line 358 "D2Launch\\src\\FrontEndCharacter.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "\"You cannot check the success status of a request while it is still processing\"", "Assertion Failed", "BC_ASSERT: !IsFetchingCharacters()" };
            return D2_ReportAssertMessage(&site, "You cannot check the success status of a request while it is still processing"); }())
            __debugbreak();
    }

    return g_00000001432EF899;
}
