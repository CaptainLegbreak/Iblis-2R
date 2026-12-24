struct Array_140F56220 { char* pData; unsigned int nCount; unsigned int nStride; };
struct Obj_140F56220 { char pad[0x48]; int nCount; };

// 0x0000000140F56220
bool sub_0000000140F56220(Obj_140F56220* pObj, Array_140F56220* pArray)
{
    int nValue = pObj->nCount - 1;
    for (unsigned int i = 0; i < pArray->nCount; ++i)
        *reinterpret_cast<int*>(pArray->pData + i * pArray->nStride) = nValue;
    return true;
}
