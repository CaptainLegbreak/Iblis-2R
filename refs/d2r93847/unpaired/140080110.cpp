// D2Client: flag 0x4 of the client globals' word at +0x65C, as 0 or 1.

struct D2ClientGlobalsStrc
{
    char _unk0x000[0x65C];
    unsigned short wFlags65C;                        // +0x65C
};

D2ClientGlobalsStrc* sub_0000000140076010_GetClientGlobals();   // 0x0000000140076010

// 0x0000000140080110
int sub_0000000140080110()
{
    return (sub_0000000140076010_GetClientGlobals()->wFlags65C >> 2) & 1;
}
