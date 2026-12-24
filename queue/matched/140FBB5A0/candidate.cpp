struct D2ResultStrc
{
    D2ResultStrc();
    int nValue;                             // 0x00
};

typedef D2ResultStrc (*D2ResolveFn)(void* pKey);

// 0x0000000140FBB5A0
void sub_0000000140FBB5A0(void** ppKey, void* pUnused, D2ResolveFn pfnResolve, int* pOut)
{
    void* pKey = *ppKey;
    *pOut = pfnResolve(pKey).nValue;
}
