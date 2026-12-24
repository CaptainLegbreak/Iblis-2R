struct sub_0000000140260D80_Pair
{
    int nFirst;
    int nSecond;
};

void sub_00000001402600F0(char* pThis, int nArg);   // 0x00000001402600F0

// 0x0000000140260D80
void sub_0000000140260D80(char* pThis)
{
    sub_0000000140260D80_Pair* pPair = (sub_0000000140260D80_Pair*)(*(char**)(pThis + 0x38) + 0x30);
    pPair->nFirst = 0;
    pPair->nSecond = 0;
    sub_00000001402600F0(pThis, 0);
}
