// Stores a pointer into slot nIndex of the table at nOffset + 0x20 inside the block.
// 0x0000000140A2B200
void sub_0000000140A2B200(void* pUnused, char* pBlock, unsigned int nOffset, unsigned int nIndex, void* pValue)
{
    ((void**)(pBlock + nOffset + 0x20))[nIndex] = pValue;
}
