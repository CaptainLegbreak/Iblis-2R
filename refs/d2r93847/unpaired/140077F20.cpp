// Whether the client globals' flag at +0x641 is set.

struct D2ClientGlobalsStrc
{
    char _unk0x000[0x641];
    unsigned char nFlag641;                                    // +0x641
};

D2ClientGlobalsStrc* sub_0000000140076010_GetClientGlobals();   // 0x0000000140076010

// 0x0000000140077F20
bool sub_0000000140077F20()
{
    return sub_0000000140076010_GetClientGlobals()->nFlag641 != 0;
}
