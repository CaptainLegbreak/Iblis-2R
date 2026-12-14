extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);

#pragma pack(push, 4)
struct Data_0000000140E13DC0
{
    int n00;                                // 0x00
    int nRows;                              // 0x04
    float* pFirst;                          // 0x08
    int nTotal;                             // 0x10
    float* pSecond;                         // 0x14
};
#pragma pack(pop)

struct Object_0000000140E13DC0
{
    void* pVtbl;                            // 0x00
    Data_0000000140E13DC0* pData;           // 0x08
};

// Copies nCount values starting at nIndex from the first array, and the matching rows of the second array.
// 0x0000000140E13DC0
void sub_0000000140E13DC0(Object_0000000140E13DC0* pObject, int nIndex, int nCount, float* pFirst, float* pSecond)
{
    Data_0000000140E13DC0* pData = pObject->pData;
    int nPerRow = pData->nTotal / pData->nRows;
    if (pFirst)
        memcpy(pFirst, &pData->pFirst[nIndex], nCount * 4);
    if (pSecond)
        memcpy(pSecond, &pData->pSecond[nPerRow * nIndex], nPerRow * nCount * 4);
}
