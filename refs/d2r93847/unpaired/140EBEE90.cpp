struct sub_0000000140EBEE90_Stack
{
    unsigned int nSize;                              // +0x00
    void** ppData;                                   // +0x08
};

void sub_0000000140EAF600(void* pItem);   // 0x0000000140EAF600

// Pops the top entry, handing it to 0x140EAF600.
// 0x0000000140EBEE90
void sub_0000000140EBEE90(sub_0000000140EBEE90_Stack* pStack)
{
    if (pStack->nSize)
    {
        sub_0000000140EAF600(pStack->ppData[pStack->nSize - 1]);
        --pStack->nSize;
    }
}
