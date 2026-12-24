void* sub_0000000140A70E20(void* pObject);   // 0x0000000140A70E20
void* sub_0000000140A91BA0(void* pTarget, void* pValue, int nIndex, void* pArg);   // 0x0000000140A91BA0

// 0x0000000140A70F20
void* sub_0000000140A70F20(void* pObject, void* pTarget, void* pArg)
{
    void* pValue = sub_0000000140A70E20(pObject);
    return sub_0000000140A91BA0(pTarget, pValue, -1, pArg);
}
