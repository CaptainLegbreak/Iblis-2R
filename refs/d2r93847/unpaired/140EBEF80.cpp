struct sub_0000000140EBEF80_Stack
{
    unsigned int nSize;                              // +0x00
    void** ppData;                                   // +0x08
};

void sub_0000000140EAF8F0(void* pItem);   // 0x0000000140EAF8F0

// Pops the top entry, handing it to 0x140EAF8F0.
// 0x0000000140EBEF80
void sub_0000000140EBEF80(sub_0000000140EBEF80_Stack* pStack)
{
    if (pStack->nSize)
    {
        sub_0000000140EAF8F0(pStack->ppData[pStack->nSize - 1]);
        --pStack->nSize;
    }
}
