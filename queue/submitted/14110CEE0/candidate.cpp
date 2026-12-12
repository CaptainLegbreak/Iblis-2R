struct D2Callable14110CEE0Strc
{
    virtual void Virtual00();
    virtual void Virtual01(int* pValue);
};

struct D2Object14110CEE0Strc
{
    char pad0x00[0x40];
    unsigned long long nStorage;        // 0x40: inline callable, or a heap pointer tagged with bit 0
};

// 0x000000014110CEE0
void sub_000000014110CEE0(D2Object14110CEE0Strc* pObject, int* pValue)
{
    int nValue = *pValue;
    D2Callable14110CEE0Strc* pCallable = (D2Callable14110CEE0Strc*)&pObject->nStorage;
    if (*(unsigned char*)pCallable & 1)
    {
        pCallable = (D2Callable14110CEE0Strc*)(*(unsigned long long*)pCallable & ~1ull);
    }
    pCallable->Virtual01(&nValue);
}
