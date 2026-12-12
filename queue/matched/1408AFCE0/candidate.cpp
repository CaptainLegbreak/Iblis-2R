struct D2Owner1408AFCE0Strc
{
    char pad0x00[0x20];
    char aMember[8];                    // 0x20
};

D2Owner1408AFCE0Strc* sub_0000000140536BB0();   // 0x0000000140536BB0
void sub_00000001405A2EB0(void* pMember, int nValue);   // 0x00000001405A2EB0

// 0x00000001408AFCE0
void sub_00000001408AFCE0()
{
    sub_00000001405A2EB0(sub_0000000140536BB0()->aMember, 0x100);
}
