// Passes the client globals' data flag (+0x9CF) to 0x1401DA090 (tail call).

struct D2ClientGlobalsStrc
{
    char _unk0x000[0x9CF];
    unsigned char nDataFlag;                         // +0x9CF
};

D2ClientGlobalsStrc* sub_0000000140076010_GetClientGlobals();   // 0x0000000140076010
void sub_00000001401DA090(unsigned char nValue);   // 0x00000001401DA090

// 0x00000001401D25E0
void sub_00000001401D25E0()
{
    sub_00000001401DA090(sub_0000000140076010_GetClientGlobals()->nDataFlag);
}
