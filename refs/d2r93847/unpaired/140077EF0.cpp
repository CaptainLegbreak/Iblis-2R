// Whether the client globals' flag at +0xB56 is set.

struct D2ClientGlobalsStrc
{
    char _unk0x000[0xB56];
    unsigned char nFlagB56;                                    // +0xB56
};

D2ClientGlobalsStrc* sub_0000000140076010_GetClientGlobals();   // 0x0000000140076010

// 0x0000000140077EF0
bool sub_0000000140077EF0()
{
    return sub_0000000140076010_GetClientGlobals()->nFlagB56 != 0;
}
