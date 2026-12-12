struct D2ResultStrc
{
    D2ResultStrc();
    int nValue;                             // 0x00
};

typedef D2ResultStrc (*D2ResolveFn)(void* pKey);

// 0x000000014103F870
void sub_000000014103F870(void** ppKey, void* pUnused, D2ResolveFn pfnResolve, int* pOut)
{
    void* pKey = *ppKey;
    *pOut = pfnResolve(pKey).nValue;
}
