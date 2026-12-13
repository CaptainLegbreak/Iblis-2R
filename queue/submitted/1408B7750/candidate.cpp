struct Pages_1408B7750
{
    void* pUnknown00;
    unsigned int** ppFirst;     // 0x08
    unsigned int** ppLast;      // 0x10
};

struct Stack_1408B7750
{
    unsigned int* pData;
};

struct Object_1408B7750
{
    char aUnknown00[0x20];
    Stack_1408B7750* pStack;    // 0x20
    unsigned long long nCount;  // 0x28
    void* pUnknown30;
    Pages_1408B7750* pPages;    // 0x38
};

// 0x00000001408B7750
bool sub_00000001408B7750(Object_1408B7750* pThis)
{
    unsigned int nHandle = pThis->pStack->pData[pThis->nCount - 1];
    unsigned long long nPage = (nHandle >> 8) & 0xFFF;
    if (nPage < (unsigned long long)(pThis->pPages->ppLast - pThis->pPages->ppFirst))
    {
        unsigned int* pEntries = pThis->pPages->ppFirst[nPage];
        if (pEntries && (pEntries[nHandle & 0xFF] & 0xFFFFF) != 0xFFFFF)
            return false;
    }
    return true;
}
