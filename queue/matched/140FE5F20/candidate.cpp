struct Source_0000000140FE5F20
{
    int* pValue;     // 0x00
    int nUnused;     // 0x08
    int nMode;       // 0x0C
};

int sub_0000000140FE56B0(void* pFirst, void* pSecond, void* pThird, int nValue, int nFlags, void* pContext);   // 0x0000000140FE56B0
int sub_0000000140FE57E0(void* pFirst, void* pSecond, void* pThird, Source_0000000140FE5F20* pSource, int nFlags, void* pContext);   // 0x0000000140FE57E0

// 0x0000000140FE5F20
int sub_0000000140FE5F20(void* pContext, void* pFirst, void* pSecond, void* pThird, Source_0000000140FE5F20* pSource, int nFlags)
{
    if (pSource->nMode == 0)
        return sub_0000000140FE56B0(pFirst, pSecond, pThird, *pSource->pValue, nFlags, pContext);
    return sub_0000000140FE57E0(pFirst, pSecond, pThird, pSource, nFlags, pContext);
}
