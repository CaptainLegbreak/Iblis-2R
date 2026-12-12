// Moves the second argument toward zero by the third without crossing zero.

// 0x0000000140A0D850
int sub_0000000140A0D850(void* pUnused, int nValue, int nStep)
{
    if (nValue >= 0)
    {
        int nResult = nValue + nStep;
        return nResult >= 0 ? nResult : 0;
    }
    int nResult = nValue - nStep;
    return nResult > 0 ? 0 : nResult;
}
