void* sub_0000000140A70E20(void* pSource);   // 0x0000000140A70E20
void* sub_0000000140A91BA0(void* pTarget, void* pValue, int nArg, void* pArg);   // 0x0000000140A91BA0

// 0x0000000140A70F60
void* sub_0000000140A70F60(void* pSource, void* pTarget, int nArg, void* pArg)
{
    return sub_0000000140A91BA0(pTarget, sub_0000000140A70E20(pSource), nArg, pArg);
}
