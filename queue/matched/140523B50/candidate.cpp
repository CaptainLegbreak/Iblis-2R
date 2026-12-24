struct Storage_14052DA40
{
    void* pUnk00;                               // 0x00
    unsigned int** pPagesBegin;                 // 0x08
    unsigned int** pPagesEnd;                   // 0x10
};

Storage_14052DA40* Assure();   // 0x0000000140526CE0
void sub_000000014052DA40(Storage_14052DA40* pThis, void* pArg, unsigned int nEntity);   // 0x000000014052DA40

// 0x0000000140523B50
int sub_0000000140523B50(void* pOwner, unsigned int nHandle)
{
    Storage_14052DA40* pPool = Assure();
    unsigned long long nPage = (nHandle >> 8) & 0xFFF;
    if (nPage >= (unsigned long long)(pPool->pPagesEnd - pPool->pPagesBegin))
        return 0;
    unsigned int* pPage = pPool->pPagesBegin[nPage];
    if (!pPage)
        return 0;
    if ((pPage[nHandle & 0xFF] & 0xFFFFF) == 0xFFFFF)
        return 0;
    sub_000000014052DA40(pPool, pOwner, nHandle);
    return 1;
}
