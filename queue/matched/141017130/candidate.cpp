struct Vector3_141017130
{
    float x, y, z;
};

// A strided array: element i is at pData + i * nStride.
struct Array_141017130
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

Vector3_141017130 sub_0000000140F08D70(int nA, int nB, const void* pSource, bool bFlag);   // 0x0000000140F08D70

// Fills every element of the destination with the vector converted from the matching source element.
// 0x0000000141017130
void sub_0000000141017130(Array_141017130* pDest, const Array_141017130* pSource, int nA, int nB)
{
    for (unsigned int i = 0; i < pDest->nCount; ++i)
    {
        *(Vector3_141017130*)(pDest->pData + i * pDest->nStride) = sub_0000000140F08D70(nA, nB, pSource->pData + i * pSource->nStride, false);
    }
}
