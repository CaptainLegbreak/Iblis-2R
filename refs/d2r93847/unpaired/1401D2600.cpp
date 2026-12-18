// Passes the client globals' data flag (+0x9CF) to 0x1401D8550 (tail call).

struct D2ClientGlobalsStrc
{
    char _unk0x000[0x9CF];
    unsigned char nDataFlag;                         // +0x9CF
};

D2ClientGlobalsStrc* sub_0000000140076010_GetClientGlobals();   // 0x0000000140076010
void sub_00000001401D8550(unsigned char nValue);   // 0x00000001401D8550

// 0x00000001401D2600
void sub_00000001401D2600()
{
    sub_00000001401D8550(sub_0000000140076010_GetClientGlobals()->nDataFlag);
}
