int sub_0000000140AE1770(void* p);   // 0x0000000140AE1770
unsigned char sub_0000000140AB7BF0(unsigned int nGroup);   // 0x0000000140AB7BF0

struct Unk140AC5B60
{
    char unk0x00[0xA8];
    void* pA8;                              // 0xA8
};

// 0x0000000140AC5B60
void sub_0000000140AC5B60(Unk140AC5B60* pThis)
{
    sub_0000000140AB7BF0(sub_0000000140AE1770(pThis->pA8));
}
