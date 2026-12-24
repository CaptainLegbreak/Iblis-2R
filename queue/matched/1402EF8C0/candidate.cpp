struct sub_00000001402EF8C0_Info { char pad[0x80]; int nValue; };
struct sub_00000001402EF8C0_Data { char pad[0x30]; sub_00000001402EF8C0_Info* pInfo; };
struct sub_00000001402EF8C0_Node { int nType; int nPad; void* pUnused; sub_00000001402EF8C0_Data* pData; };

static sub_00000001402EF8C0_Data* sub_00000001402EF8C0_GetData(sub_00000001402EF8C0_Node* pNode)
{
    if (pNode && pNode->nType == 1)
        return pNode->pData;
    return 0;
}

// 0x00000001402EF8C0
int sub_00000001402EF8C0(sub_00000001402EF8C0_Node* pNode)
{
    sub_00000001402EF8C0_Data* pData = sub_00000001402EF8C0_GetData(pNode);
    sub_00000001402EF8C0_Info* pInfo = pData ? pData->pInfo : 0;
    return pInfo->nValue;
}
