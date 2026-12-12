struct sub_00000001402A8AF0_Pair
{
    int nFirst;
    int nSecond;
};

void sub_00000001402A7E60(char* pThis, int nArg);   // 0x00000001402A7E60

// 0x00000001402A8AF0
void sub_00000001402A8AF0(char* pThis)
{
    sub_00000001402A8AF0_Pair* pPair = (sub_00000001402A8AF0_Pair*)(*(char**)(pThis + 0x38) + 0x30);
    pPair->nFirst = 0;
    pPair->nSecond = 0;
    sub_00000001402A7E60(pThis, 0);
}
