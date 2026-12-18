struct D2ClientGlobalsStrc
{
    char _unk0x00[0xDC8];
    unsigned char nFlagDC8;                          // +0xDC8
};

D2ClientGlobalsStrc* sub_0000000140076010_GetClientGlobals();   // 0x0000000140076010
extern bool g_0000000142A23274;   // 0x0000000142A23274

// 0x0000000140077E10
bool sub_0000000140077E10()
{
    return sub_0000000140076010_GetClientGlobals()->nFlagDC8 || g_0000000142A23274;
}
