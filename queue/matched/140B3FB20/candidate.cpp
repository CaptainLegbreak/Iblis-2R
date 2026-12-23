int sub_0000000140B5B6D0(void* p);   // 0x0000000140B5B6D0
unsigned char sub_0000000140B31BB0(unsigned int nGroup);   // 0x0000000140B31BB0

struct Unk140B3FB20
{
    char unk0x00[0xA8];
    void* pA8;                              // 0xA8
};

// 0x0000000140B3FB20
void sub_0000000140B3FB20(Unk140B3FB20* pThis)
{
    sub_0000000140B31BB0(sub_0000000140B5B6D0(pThis->pA8));
}
