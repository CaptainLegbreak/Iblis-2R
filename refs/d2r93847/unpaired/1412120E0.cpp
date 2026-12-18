// Returns the image buffer, allocating it on first use: size = +0x18 * +0x14 * +0x10 (stored at +0x08). Written from the
// disassembly.

struct sub_00000001412120E0_Image
{
    void* pData;                                     // +0x00
    unsigned long long nSize;                        // +0x08
    unsigned int nWidth;                             // +0x10
    unsigned int nHeight;                            // +0x14
    unsigned int nBytesPerPixel;                     // +0x18
};

void* operator new(unsigned long long nSize);   // 0x000000014123AFD0

// 0x00000001412120E0
void* sub_00000001412120E0(sub_00000001412120E0_Image* pImage)
{
    if (!pImage->pData)
    {
        pImage->pData = nullptr;
        pImage->nSize = pImage->nBytesPerPixel * pImage->nHeight * pImage->nWidth;
        pImage->pData = operator new(pImage->nSize);
    }

    return pImage->pData;
}
