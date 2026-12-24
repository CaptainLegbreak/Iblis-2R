extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);

void sub_0000000140794420(unsigned int* pValues, unsigned int nValue, unsigned int nCount);   // 0x0000000140794420

struct Value_140F7EF90
{
    const void* pData;      // +0x00
    int nExtra;             // +0x08
    int nType;              // +0x0C
};

struct Source_140F7EF90
{
    char pad00[0xD8];
    Value_140F7EF90 tValue; // +0xD8
};

struct Context_140F7EF90
{
    void* pUnused;          // +0x00
    Source_140F7EF90** ppSource;   // +0x08
};

struct Target_140F7EF90
{
    void* pDest;            // +0x00
    unsigned int nCount;    // +0x08
    unsigned int nStride;   // +0x0C
};

// Writes the source's value into the target: a fill when the value is a plain int, otherwise a copy of the raw bytes.
// 0x0000000140F7EF90
void sub_0000000140F7EF90(const Target_140F7EF90* pThis, const Context_140F7EF90* pContext)
{
    Value_140F7EF90 tValue = (*pContext->ppSource)->tValue;
    if (tValue.nType == 0)
    {
        sub_0000000140794420((unsigned int*)pThis->pDest, *(const int*)tValue.pData, (int)pThis->nCount);
        return;
    }
    unsigned int nSize = pThis->nStride ? pThis->nStride * pThis->nCount : 4;
    memcpy(pThis->pDest, tValue.pData, nSize);
}
