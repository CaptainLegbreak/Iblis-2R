// Re-maps the three colour channels of an image: each new channel takes the old channel picked by the permutation,
// with its scale and offset multiplied by the given factor and the new offset added; the pixel bytes are swizzled the
// same way.
struct Vec4_140E1BCA0
{
    float x, y, z, w;
};

struct Vec4i_140E1BCA0
{
    int x, y, z, w;
};

struct Image_140E1BCA0
{
    char unk0x00[4];
    float aScale[3];                        // 0x04
    float aOffset[3];                       // 0x10
    int nSize;                              // 0x1C
    unsigned char* pData;                   // 0x20
};

struct Owner_140E1BCA0
{
    void* pVtbl;                            // 0x00
    Image_140E1BCA0* pImage;                // 0x08

    void Remap(void* pUnused, const Vec4_140E1BCA0* pFactor, const Vec4_140E1BCA0* pAdd, const Vec4i_140E1BCA0* pPick);
};

// 0x0000000140E1BCA0
void Owner_140E1BCA0::Remap(void* pUnused, const Vec4_140E1BCA0* pFactor, const Vec4_140E1BCA0* pAdd, const Vec4i_140E1BCA0* pPick)
{
    Image_140E1BCA0* pImg = pImage;
    int nCount = pImg->nSize / 4;
    float aScale[16];
    float aOffset[16];
    for (int i = 0; i < 3; ++i)
    {
        aScale[i * 4] = pImg->aScale[i];
        aOffset[i * 4] = pImg->aOffset[i];
    }
    for (int i = 0; i < 3; ++i)
    {
        int k = pPick[i].x;
        pImg->aScale[i] = aScale[k] * pFactor[i].x;
        pImg->aOffset[i] = aOffset[k] * pFactor[i].x + pAdd[i].x;
    }
    unsigned char* p = pImg->pData + nCount;
    for (int i = 0; i < nCount; ++i)
    {
        unsigned char aPixel[16];
        aPixel[0] = p[0];
        aPixel[4] = p[1];
        aPixel[8] = p[2];
        p[0] = aPixel[pPick[0].x];
        p[1] = aPixel[pPick[1].x];
        p[2] = aPixel[pPick[2].x];
        p += 3;
    }
}
