void* sub_0000000140AEABB0(void* pSource);   // 0x0000000140AEABB0
void* sub_0000000140B0B930(void* pTarget, void* pValue, int nArg, void* pArg);   // 0x0000000140B0B930

// 0x0000000140AEACF0
void* sub_0000000140AEACF0(void* pSource, void* pTarget, int nArg, void* pArg)
{
    return sub_0000000140B0B930(pTarget, sub_0000000140AEABB0(pSource), nArg, pArg);
}
