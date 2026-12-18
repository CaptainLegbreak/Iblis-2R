struct sub_0000000140425A80_Context
{
    int nResult;                                     // +0x00
    void* pTarget;                                   // +0x08
};

int sub_0000000140508020(void* pTarget, void* pValue, int nType);   // 0x0000000140508020

// 0x0000000140425A80
void sub_0000000140425A80(void* pUnused, void* pValue, sub_0000000140425A80_Context* pContext)
{
    if (sub_0000000140508020(pContext->pTarget, pValue, 8))
    {
        pContext->nResult = 1;
    }
}
