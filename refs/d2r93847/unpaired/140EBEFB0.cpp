struct sub_0000000140EBEFB0_Stack
{
    unsigned int nSize;                              // +0x00
    void** ppData;                                   // +0x08
};

void sub_0000000140EAF980(void* pItem);   // 0x0000000140EAF980

// Pops the top entry, handing it to 0x140EAF980.
// 0x0000000140EBEFB0
void sub_0000000140EBEFB0(sub_0000000140EBEFB0_Stack* pStack)
{
    if (pStack->nSize)
    {
        sub_0000000140EAF980(pStack->ppData[pStack->nSize - 1]);
        --pStack->nSize;
    }
}
