// Applies 0x140C065E0 with the same value to the members at +0x08 and +0x18. Written from the disassembly.

struct sub_0000000140ACBD50_Self
{
    char _unk0x00[0x8];
    unsigned char aFirst[0x10];                      // +0x08
    unsigned char aSecond[0x10];                     // +0x18
};

void sub_0000000140C065E0(void* pMember, int nValue);   // 0x0000000140C065E0

// 0x0000000140ACBD50
void sub_0000000140ACBD50(sub_0000000140ACBD50_Self* pSelf, int nValue)
{
    sub_0000000140C065E0(pSelf->aFirst, nValue);
    sub_0000000140C065E0(pSelf->aSecond, nValue);
}
