void* sub_0000000140AEABB0(void* pObject);   // 0x0000000140AEABB0
void* sub_0000000140B0B930(void* pTarget, void* pValue, int nIndex, void* pArg);   // 0x0000000140B0B930

// 0x0000000140AEACB0
void* sub_0000000140AEACB0(void* pObject, void* pTarget, void* pArg)
{
    void* pValue = sub_0000000140AEABB0(pObject);
    return sub_0000000140B0B930(pTarget, pValue, -1, pArg);
}
