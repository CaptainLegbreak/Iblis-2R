extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

#pragma pack(push, 4)
struct Element_14100D120
{
    unsigned long long nValue;              // 0x00
    int nExtra;                             // 0x08
};
#pragma pack(pop)

struct StridedBuffer_14100D120
{
    unsigned char* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

// Zeroes every element of a strided buffer, with one memset when the elements are packed.
// 0x000000014100D120
void sub_000000014100D120(StridedBuffer_14100D120* pBuffer)
{
    if (!pBuffer->pData || !pBuffer->nCount)
        return;
    if (pBuffer->nStride == sizeof(Element_14100D120))
    {
        memset(pBuffer->pData, 0, pBuffer->nCount * sizeof(Element_14100D120));
        return;
    }
    Element_14100D120 tZero = {};
    for (unsigned int i = 0; i < pBuffer->nCount; ++i)
        *(Element_14100D120*)(pBuffer->pData + i * pBuffer->nStride) = tZero;
}
