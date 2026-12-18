// Msg.cpp: sends a client trade message (command 0x2C, verified with a message: the
// "Are you using the right overload?" BC_VERIFY) with its payload length (+0x01) plus the 3-byte header.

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

#pragma pack(push, 1)
struct sub_00000001400ED0E0_Message
{
    unsigned char nCmd;                              // +0x00
    unsigned short nLength;                          // +0x01
};
#pragma pack(pop)

// D2RLoader redirected this call to D2RCore (0x143E2B73C); the original callee is unknown, so it has no marker.
void sub_0000000143E2B73C_Unknown(sub_00000001400ED0E0_Message* pMessage, int nSize);

// 0x00000001400ED0E0
void sub_00000001400ED0E0(sub_00000001400ED0E0_Message* pMessage)
{
    if (pMessage->nCmd != 0x2C)
    {
        if ([](...) -> bool
        {
#line 504 "D2Client\\src\\Game\\Msg.cpp"
            static D2DetailedAssertSite site = { __FILE__, __LINE__, "\"Are you using the right overload?\"", "Verification Failed", "BC_VERIFY: tCmd.command == ANTICHEAT_PROTECTED_CONSTANT(CCMD_TRADESETTING)" };
            return D2_ReportAssertMessage(&site, "Are you using the right overload?");
        }())
            __debugbreak();
    }

    sub_0000000143E2B73C_Unknown(pMessage, pMessage->nLength + 3);
}
