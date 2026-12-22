struct IntArray_00000001402675C0
{
    int* pData;                             // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10
};
void sub_0000000140265FD0(IntArray_00000001402675C0* self, unsigned long long count);   // 0x0000000140265FD0

// A decoded video frame: three 8-bit planes with a stride each.
struct Frame_140D16450
{
    char unk00[0x18];                       // 0x00
    unsigned int nWidth;                    // 0x18
    unsigned int nHeight;                   // 0x1C
    char unk20[0x10];                       // 0x20
    const unsigned char* apPlanes[3];       // 0x30
    char unk48[8];                          // 0x48
    unsigned int anStrides[3];              // 0x50
};

struct Pixels_140D16450
{
    char unk00[8];                          // 0x00
    IntArray_00000001402675C0 tPixels;      // 0x08
    unsigned int nPitch;                    // 0x20
};

struct Texture_140D16450
{
    char unk00[0x80];                       // 0x00
    Pixels_140D16450* pPixels;              // 0x80

    void Upload(const Frame_140D16450* pFrame);
};

// Packs the frame's three planes into one 32-bit texel each (third plane lowest, opaque), on rows of 1 KB multiples.
// 0x0000000140D16450
void Texture_140D16450::Upload(const Frame_140D16450* pFrame)
{
    if (!pPixels)
        return;
    unsigned int nPitch = (pFrame->nWidth * 4 + 1023) & ~1023u;
    pPixels->nPitch = nPitch;
    sub_0000000140265FD0(&pPixels->tPixels, nPitch * pFrame->nHeight / sizeof(int));

    unsigned int nRow = nPitch / 4;
    unsigned int nWidth = pFrame->nWidth;
    unsigned int nHeight = pFrame->nHeight;
    unsigned int nStride0 = pFrame->anStrides[0];
    unsigned int nStride1 = pFrame->anStrides[1];
    unsigned int nStride2 = pFrame->anStrides[2];
    unsigned int* pPixelData = (unsigned int*)pPixels->tPixels.pData;
    for (unsigned int y = 0; y < nHeight; ++y)
    {
        unsigned int* pOut = pPixelData + y * nRow;
        const unsigned char* p0 = pFrame->apPlanes[0] + y * nStride0;
        const unsigned char* p1 = pFrame->apPlanes[1] + y * nStride1;
        const unsigned char* p2 = pFrame->apPlanes[2] + y * nStride2;
        for (unsigned int x = 0; x < nWidth; ++x)
        {
            unsigned char g = *p0++, r = *p1++, b = *p2++;
            *pOut++ = (((r << 8) | g) << 8) | b | 0xFF000000;
        }
    }
}
