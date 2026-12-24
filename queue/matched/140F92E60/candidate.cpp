struct Vector3_140F92E60
{
    float x, y, z;
};

// A strided array: element i is at pData + i * nStride.
struct Array_140F92E60
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

Vector3_140F92E60 sub_0000000140E84A40(int nA, int nB, const void* pSource, bool bFlag);   // 0x0000000140E84A40

// Fills every element of the destination with the vector converted from the matching source element.
// 0x0000000140F92E60
void sub_0000000140F92E60(Array_140F92E60* pDest, const Array_140F92E60* pSource, int nA, int nB)
{
    for (unsigned int i = 0; i < pDest->nCount; ++i)
    {
        *(Vector3_140F92E60*)(pDest->pData + i * pDest->nStride) = sub_0000000140E84A40(nA, nB, pSource->pData + i * pSource->nStride, false);
    }
}
