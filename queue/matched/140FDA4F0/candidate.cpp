struct Array_140FDA4F0 { char* pData; unsigned int nCount; unsigned int nStride; };
struct Obj_140FDA4F0 { char pad[0x48]; int nCount; };

// 0x0000000140FDA4F0
bool sub_0000000140FDA4F0(Obj_140FDA4F0* pObj, Array_140FDA4F0* pArray)
{
    int nValue = pObj->nCount - 1;
    for (unsigned int i = 0; i < pArray->nCount; ++i)
        *reinterpret_cast<int*>(pArray->pData + i * pArray->nStride) = nValue;
    return true;
}
