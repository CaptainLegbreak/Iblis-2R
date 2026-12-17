// 0x0000000140075FF0  assert reporting
// D2_ReportDetailedAssert: reports a detailed assert site with no message, by passing the reporter (0x14122A020, a
// jump through an import slot) an argument list that holds only the empty string.

struct D2DetailedAssertSite
{
    const char* szFile;
    int nLine;
    const char* szExpression;
    const char* szTitle;
    const char* szDetails;
};

struct D2AssertArgsStrc
{
    const char* szMessage;                           // +0x00
};

extern const char gszEmptyAssertText[];   // 0x0000000141CB7F00
bool sub_000000014122A020(D2DetailedAssertSite* pSite, const D2AssertArgsStrc* pArgs);   // 0x000000014122A020

// 0x0000000140075FF0
bool D2_ReportDetailedAssert(D2DetailedAssertSite* pSite)
{
    D2AssertArgsStrc tArgs;
    tArgs.szMessage = gszEmptyAssertText;
    return sub_000000014122A020(pSite, &tArgs);
}
