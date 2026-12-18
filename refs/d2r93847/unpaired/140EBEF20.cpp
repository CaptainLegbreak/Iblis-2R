struct sub_0000000140EBEF20_Stack
{
    unsigned int nSize;                              // +0x00
    void** ppData;                                   // +0x08
};

void sub_0000000140EAF7A0(void* pItem);   // 0x0000000140EAF7A0

// Pops the top entry, handing it to 0x140EAF7A0.
// 0x0000000140EBEF20
void sub_0000000140EBEF20(sub_0000000140EBEF20_Stack* pStack)
{
    if (pStack->nSize)
    {
        sub_0000000140EAF7A0(pStack->ppData[pStack->nSize - 1]);
        --pStack->nSize;
    }
}
