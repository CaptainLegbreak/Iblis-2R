// Passes the client globals' data flag (+0x9CF) to 0x14029A460 (tail call).

struct D2ClientGlobalsStrc
{
    char _unk0x000[0x9CF];
    unsigned char nDataFlag;                         // +0x9CF
};

D2ClientGlobalsStrc* sub_0000000140076010_GetClientGlobals();   // 0x0000000140076010
void sub_000000014029A460(unsigned char nValue);   // 0x000000014029A460

// 0x00000001401D2860
void sub_00000001401D2860()
{
    sub_000000014029A460(sub_0000000140076010_GetClientGlobals()->nDataFlag);
}
