struct Info_140F461E0 { char pad00[0x44]; int n44; };
struct Node_140F461E0 { char pad00[0x10]; int nType; char pad14[0x5C]; Info_140F461E0* pInfo; };
struct Object_140F461E0 { char pad00[0x18]; Node_140F461E0* pNode; };
struct Arg_140F461E0 { void* pData; int nCount; int nKind; };

void sub_0000000140794420(unsigned int* pValues, unsigned int nValue, unsigned int nCount);   // 0x0000000140794420

// 0x0000000140F461E0
bool sub_0000000140F461E0(Object_140F461E0* pThis, Arg_140F461E0* pArg)
{
    Node_140F461E0* pNode = pThis->pNode;
    if (!pNode || pNode->nType != 6)
        return false;
    void* pData = pArg->pData;
    if (!pData)
        return false;
    int nCount = pArg->nCount;
    if (!nCount || pArg->nKind != 4)
        return false;
    if (pNode->pInfo)
        sub_0000000140794420((unsigned int*)pData, pNode->pInfo->n44, nCount);
    else
        sub_0000000140794420((unsigned int*)pData, 0, nCount);
    return true;
}
