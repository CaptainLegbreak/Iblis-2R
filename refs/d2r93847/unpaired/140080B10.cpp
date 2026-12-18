// D2Client: sets flag 0x8 in the client globals' word at +0x65C.

struct D2ClientGlobalsStrc
{
    char _unk0x000[0x65C];
    unsigned short wFlags65C;                        // +0x65C
};

D2ClientGlobalsStrc* sub_0000000140076010_GetClientGlobals();   // 0x0000000140076010

// 0x0000000140080B10
void sub_0000000140080B10()
{
    sub_0000000140076010_GetClientGlobals()->wFlags65C |= 8;
}
