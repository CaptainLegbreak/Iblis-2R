extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);

void sub_0000000140805540(unsigned int* pValues, unsigned int nValue, unsigned int nCount);   // 0x0000000140805540

struct Value_141003260
{
    const void* pData;      // +0x00
    int nExtra;             // +0x08
    int nType;              // +0x0C
};

struct Source_141003260
{
    char pad00[0xD8];
    Value_141003260 tValue; // +0xD8
};

struct Context_141003260
{
    void* pUnused;          // +0x00
    Source_141003260** ppSource;   // +0x08
};

struct Target_141003260
{
    void* pDest;            // +0x00
    unsigned int nCount;    // +0x08
    unsigned int nStride;   // +0x0C
};

// Writes the source's value into the target: a fill when the value is a plain int, otherwise a copy of the raw bytes.
// 0x0000000141003260
void sub_0000000141003260(const Target_141003260* pThis, const Context_141003260* pContext)
{
    Value_141003260 tValue = (*pContext->ppSource)->tValue;
    if (tValue.nType == 0)
    {
        sub_0000000140805540((unsigned int*)pThis->pDest, *(const int*)tValue.pData, (int)pThis->nCount);
        return;
    }
    unsigned int nSize = pThis->nStride ? pThis->nStride * pThis->nCount : 4;
    memcpy(pThis->pDest, tValue.pData, nSize);
}
