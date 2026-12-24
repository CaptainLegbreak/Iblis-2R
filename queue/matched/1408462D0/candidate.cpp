struct Pages_1408462D0
{
    void* pUnknown00;
    unsigned int** ppFirst;     // 0x08
    unsigned int** ppLast;      // 0x10
};

struct Stack_1408462D0
{
    unsigned int* pData;
};

struct Object_1408462D0
{
    char aUnknown00[0x20];
    Stack_1408462D0* pStack;    // 0x20
    unsigned long long nCount;  // 0x28
    void* pUnknown30;
    Pages_1408462D0* pPages;    // 0x38
};

// 0x00000001408462D0
bool sub_00000001408462D0(Object_1408462D0* pThis)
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
