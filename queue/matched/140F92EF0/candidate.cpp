struct Vector3_140F92EF0
{
    float x, y, z;
};

// A strided array: element i is at pData + i * nStride.
struct Array_140F92EF0
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

Vector3_140F92EF0 sub_0000000140E847B0(int nA, int nB, const void* pSource, bool bFlag);   // 0x0000000140E847B0

// Fills every element of the destination with the vector converted from the matching source element.
// 0x0000000140F92EF0
void sub_0000000140F92EF0(Array_140F92EF0* pDest, const Array_140F92EF0* pSource, int nA, int nB)
{
    for (unsigned int i = 0; i < pDest->nCount; ++i)
    {
        *(Vector3_140F92EF0*)(pDest->pData + i * pDest->nStride) = sub_0000000140E847B0(nA, nB, pSource->pData + i * pSource->nStride, false);
    }
}
