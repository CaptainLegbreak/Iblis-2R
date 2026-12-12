unsigned char sub_0000000140B3D0A0(void* pFirst, void* pSecond, void* pThird, void* pFourth, int nValue);   // 0x0000000140B3D0A0

// 0x0000000140B3D210
unsigned char sub_0000000140B3D210(void* pFirst, void* pSecond, void* pThird, void* pFourth, int nValue, void (*pfnReport)(void* pContext, unsigned char nResult), void* pContext)
{
    const unsigned char nResult = sub_0000000140B3D0A0(pFirst, pSecond, pThird, pFourth, nValue);
    if (nResult == 6 || nResult == 7 || nResult == 3)
    {
        return nResult;
    }

    pfnReport(pContext, nResult);
    return 0;
}
