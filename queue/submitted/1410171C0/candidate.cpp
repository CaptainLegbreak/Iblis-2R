struct Vector3_1410171C0
{
    float x, y, z;
};

// A strided array: element i is at pData + i * nStride.
struct Array_1410171C0
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

Vector3_1410171C0 sub_0000000140F08AE0(int nA, int nB, const void* pSource, bool bFlag);   // 0x0000000140F08AE0

// Fills every element of the destination with the vector converted from the matching source element.
// 0x00000001410171C0
void sub_00000001410171C0(Array_1410171C0* pDest, const Array_1410171C0* pSource, int nA, int nB)
{
    for (unsigned int i = 0; i < pDest->nCount; ++i)
    {
        *(Vector3_1410171C0*)(pDest->pData + i * pDest->nStride) = sub_0000000140F08AE0(nA, nB, pSource->pData + i * pSource->nStride, false);
    }
}
