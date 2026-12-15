struct Span_141003470 { void* pData; unsigned int nCount; unsigned int nStride; };
struct IndexSpan_141003470 { unsigned int* pData; unsigned int nCount; unsigned int nStride; };
struct Flag_141003470 { unsigned char bSet : 1; unsigned char nRest : 7; };
struct Table_141003470 { char pad00[0x48]; Flag_141003470* pFlags; };
struct Node_141003470 { char pad00[0x10]; Table_141003470* pTable; IndexSpan_141003470 tIndices; int nIndex; };
struct Arg_141003470 { char pad00[8]; Node_141003470* pNode; };

void sub_0000000140805540(void* pData, int nValue, int nCount); // 0x0000000140805540

// 0x0000000141003470
void sub_0000000141003470(Span_141003470* pDst, Arg_141003470* pArg)
{
    Node_141003470* pNode = pArg->pNode;
    Flag_141003470* pFlags = pNode->pTable->pFlags;
    int nIndex = pNode->nIndex;
    if (nIndex >= 0)
    {
        sub_0000000140805540(pDst->pData, pFlags[(unsigned int)nIndex].bSet ? -1 : 0, pDst->nCount);
        return;
    }
    IndexSpan_141003470 tIndices = pNode->tIndices;
    int* pOut = (int*)pDst->pData;
    unsigned int nBytes = pDst->nStride ? pDst->nStride * pDst->nCount : 4;
    int* pEnd = (int*)((char*)pOut + nBytes);
    const unsigned int* pIn = tIndices.pData;
    for (; pOut < pEnd; ++pOut, ++pIn)
        *pOut = -(int)pFlags[*pIn].bSet;
}
