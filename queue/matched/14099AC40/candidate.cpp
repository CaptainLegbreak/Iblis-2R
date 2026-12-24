// Moves the second argument toward zero by the third without crossing zero.

// 0x000000014099AC40
int sub_000000014099AC40(void* pUnused, int nValue, int nStep)
{
    if (nValue >= 0)
    {
        int nResult = nValue + nStep;
        return nResult >= 0 ? nResult : 0;
    }
    int nResult = nValue - nStep;
    return nResult > 0 ? 0 : nResult;
}
