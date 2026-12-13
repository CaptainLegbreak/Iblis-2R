struct sub_00000001410EAD10_Obj
{
    void* pUser;
    void* (*pfnCall)(void* pContext, int nId, void* pData, int nValue, void* pArg1, void* pArg2);
    char pad[8];
    char aData[0x28];
    int nId;
    char pad2[4];
    void* pContext;
};

// 0x00000001410EAD10
void* sub_00000001410EAD10(sub_00000001410EAD10_Obj* pThis, int* pValue, void* pArg1, void* pArg2)
{
    return pThis->pfnCall(pThis->pContext, pThis->nId, pThis->aData, *pValue, pArg1, pArg2);
}
