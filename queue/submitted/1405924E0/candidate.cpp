struct Pool_1405924E0
{
    void* pUnk00;                               // 0x00
    unsigned int** pPagesBegin;                 // 0x08
    unsigned int** pPagesEnd;                   // 0x10
};

Pool_1405924E0* sub_0000000140595610();   // 0x0000000140595610
void sub_000000014059C370(Pool_1405924E0* pPool, void* pOwner, unsigned int nHandle);   // 0x000000014059C370

// 0x00000001405924E0
int sub_00000001405924E0(void* pOwner, unsigned int nHandle)
{
    Pool_1405924E0* pPool = sub_0000000140595610();
    unsigned long long nPage = (nHandle >> 8) & 0xFFF;
    if (nPage >= (unsigned long long)(pPool->pPagesEnd - pPool->pPagesBegin))
        return 0;
    unsigned int* pPage = pPool->pPagesBegin[nPage];
    if (!pPage)
        return 0;
    if ((pPage[nHandle & 0xFF] & 0xFFFFF) == 0xFFFFF)
        return 0;
    sub_000000014059C370(pPool, pOwner, nHandle);
    return 1;
}
