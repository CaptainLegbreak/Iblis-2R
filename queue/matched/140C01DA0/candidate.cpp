struct Manager;
Manager* sub_0000000140C062C0();   // 0x0000000140C062C0
void sub_0000000140C0D600(void* p, int n);   // 0x0000000140C0D600

// 0x0000000140C01DA0
void sub_0000000140C01DA0(int nMode)
{
    int nValue = 0;
    switch (nMode)
    {
    case 0:
        nValue = 0;
        break;
    case 1:
        nValue = 1;
        break;
    case 2:
        nValue = 2;
        break;
    case 3:
        nValue = 3;
        break;
    }
    sub_0000000140C0D600((char*)sub_0000000140C062C0() + 0x5089B0, nValue);
}
