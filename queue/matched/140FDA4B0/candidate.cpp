// Fills every element of a strided array with the object's 30-bit id (0 when it has none).
struct sub_0000000140FDA4B0_Info
{
    char unk0x00[0x10];   // +0x00
    unsigned int nBits;   // +0x10
};

struct sub_0000000140FDA4B0_Object
{
    char unk0x00[0x18];                    // +0x00
    sub_0000000140FDA4B0_Info* pInfo;      // +0x18
};

struct sub_0000000140FDA4B0_Array
{
    char* pData;            // +0x00
    unsigned int nCount;    // +0x08
    unsigned int nStride;   // +0x0C
};

// 0x0000000140FDA4B0
bool sub_0000000140FDA4B0(const sub_0000000140FDA4B0_Object* pObject, sub_0000000140FDA4B0_Array* pArray)
{
    unsigned int nId = pObject->pInfo ? pObject->pInfo->nBits & 0x3FFFFFFF : 0;
    for (unsigned int i = 0; i < pArray->nCount; ++i)
        *(unsigned int*)(pArray->pData + i * pArray->nStride) = nId;
    return true;
}
