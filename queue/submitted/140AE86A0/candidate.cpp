struct sub_0000000140AE86A0_Range
{
    void* pBegin;
    void* pEnd;
};

// 0x0000000140AE86A0
void sub_0000000140AE86A0(char* pThis)
{
    sub_0000000140AE86A0_Range* pRange = *(sub_0000000140AE86A0_Range**)(pThis + 8);
    pRange->pEnd = pRange->pBegin;
}
