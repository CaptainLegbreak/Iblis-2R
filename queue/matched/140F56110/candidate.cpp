struct Stream_140F56110
{
    char* pData;            // 0x00
    unsigned int nCount;    // 0x08
    unsigned int nStride;   // 0x0C
};

struct Scaler_140F56110
{
    char pad00[0x50];
    float fScale;           // 0x50
};

// Converts each integer element of the source to a float times the scale.
// 0x0000000140F56110
bool sub_0000000140F56110(Scaler_140F56110* pScaler, const Stream_140F56110* pSource, Stream_140F56110* pDest)
{
    const float fScale = pScaler->fScale;
    for (unsigned int i = 0; i < pDest->nCount; ++i)
        *reinterpret_cast<float*>(pDest->pData + i * pDest->nStride) = static_cast<float>(*reinterpret_cast<const int*>(pSource->pData + i * pSource->nStride)) * fScale;
    return true;
}
