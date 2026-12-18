// Whether the client globals' flag at +0xDC8 is set.

struct D2ClientGlobalsStrc
{
    char _unk0x000[0xDC8];
    unsigned char nFlagDC8;                                    // +0xDC8
};

D2ClientGlobalsStrc* sub_0000000140076010_GetClientGlobals();   // 0x0000000140076010

// 0x0000000140077D80
bool sub_0000000140077D80()
{
    return sub_0000000140076010_GetClientGlobals()->nFlagDC8 != 0;
}
