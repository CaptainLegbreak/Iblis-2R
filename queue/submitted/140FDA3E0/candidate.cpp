struct Stream_140FDA3E0
{
    char* pData;            // 0x00
    unsigned int nCount;    // 0x08
    unsigned int nStride;   // 0x0C
};

struct Scaler_140FDA3E0
{
    char pad00[0x50];
    float fScale;           // 0x50
};

// Converts each integer element of the source to a float times the scale.
// 0x0000000140FDA3E0
bool sub_0000000140FDA3E0(Scaler_140FDA3E0* pScaler, const Stream_140FDA3E0* pSource, Stream_140FDA3E0* pDest)
{
    const float fScale = pScaler->fScale;
    for (unsigned int i = 0; i < pDest->nCount; ++i)
        *reinterpret_cast<float*>(pDest->pData + i * pDest->nStride) = static_cast<float>(*reinterpret_cast<const int*>(pSource->pData + i * pSource->nStride)) * fScale;
    return true;
}
