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

bool sub_00000001408B7750(Object_1408B7750* pThis);   // 0x00000001408B7750

struct Iterator_1408B76A0
{
    void* pUnknown00;               // 0x00
    void* pUnknown08;               // 0x08
    void* pUnknown10;               // 0x10
    unsigned long long nBegin;      // 0x18
    Stack_1408B7750* pStack;        // 0x20
    unsigned long long nCount;      // 0x28
    void* pUnknown30;               // 0x30
    Pages_1408B7750* pPages;        // 0x38
};

inline bool IsStale_1408B76A0(Iterator_1408B76A0* pThis)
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

// 0x1408B76A0
Iterator_1408B76A0* sub_00000001408B76A0(Iterator_1408B76A0* pThis)
{
    pThis->pUnknown00 = nullptr;
    pThis->pUnknown08 = nullptr;
    pThis->pUnknown10 = nullptr;
    pThis->nBegin = 0;
    pThis->pStack = nullptr;
    pThis->nCount = 0;
    pThis->pUnknown30 = nullptr;
    pThis->pPages = nullptr;
    if (pThis->nBegin != pThis->nCount && !IsStale_1408B76A0(pThis))
    {
        do
        {
            --pThis->nCount;
        } while (pThis->nBegin != pThis->nCount && !sub_00000001408B7750((Object_1408B7750*)pThis));
    }
    return pThis;
}
