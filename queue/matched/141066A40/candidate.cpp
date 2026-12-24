struct sub_0000000141066A40_Obj
{
    void* pUser;
    void* (*pfnCall)(void* pContext, int nId, void* pData, int nValue, void* pArg1, void* pArg2);
    char pad[8];
    char aData[0x28];
    int nId;
    char pad2[4];
    void* pContext;
};

// 0x0000000141066A40
void* sub_0000000141066A40(sub_0000000141066A40_Obj* pThis, int* pValue, void* pArg1, void* pArg2)
{
    return pThis->pfnCall(pThis->pContext, pThis->nId, pThis->aData, *pValue, pArg1, pArg2);
}
