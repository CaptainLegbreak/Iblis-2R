struct sub_000000014033A510_Info { char pad[0x80]; int nValue; };
struct sub_000000014033A510_Data { char pad[0x38]; sub_000000014033A510_Info* pInfo; };
struct sub_000000014033A510_Node { int nType; int nPad; void* pUnused; sub_000000014033A510_Data* pData; };

static sub_000000014033A510_Data* sub_000000014033A510_GetData(sub_000000014033A510_Node* pNode)
{
    if (pNode && pNode->nType == 1)
        return pNode->pData;
    return 0;
}

// 0x000000014033A510
int sub_000000014033A510(sub_000000014033A510_Node* pNode)
{
    sub_000000014033A510_Data* pData = sub_000000014033A510_GetData(pNode);
    sub_000000014033A510_Info* pInfo = pData ? pData->pInfo : 0;
    return pInfo->nValue;
}
