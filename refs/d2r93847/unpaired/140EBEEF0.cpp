struct sub_0000000140EBEEF0_Stack
{
    unsigned int nSize;                              // +0x00
    void** ppData;                                   // +0x08
};

void sub_0000000140EAF730(void* pItem);   // 0x0000000140EAF730

// Pops the top entry, handing it to 0x140EAF730.
// 0x0000000140EBEEF0
void sub_0000000140EBEEF0(sub_0000000140EBEEF0_Stack* pStack)
{
    if (pStack->nSize)
    {
        sub_0000000140EAF730(pStack->ppData[pStack->nSize - 1]);
        --pStack->nSize;
    }
}
