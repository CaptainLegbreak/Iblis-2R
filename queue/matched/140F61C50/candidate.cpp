struct Source_0000000140F61C50
{
    int* pValue;     // 0x00
    int nUnused;     // 0x08
    int nMode;       // 0x0C
};

int sub_0000000140F613E0(void* pFirst, void* pSecond, void* pThird, int nValue, int nFlags, void* pContext);   // 0x0000000140F613E0
int sub_0000000140F61510(void* pFirst, void* pSecond, void* pThird, Source_0000000140F61C50* pSource, int nFlags, void* pContext);   // 0x0000000140F61510

// 0x0000000140F61C50
int sub_0000000140F61C50(void* pContext, void* pFirst, void* pSecond, void* pThird, Source_0000000140F61C50* pSource, int nFlags)
{
    if (pSource->nMode == 0)
        return sub_0000000140F613E0(pFirst, pSecond, pThird, *pSource->pValue, nFlags, pContext);
    return sub_0000000140F61510(pFirst, pSecond, pThird, pSource, nFlags, pContext);
}
