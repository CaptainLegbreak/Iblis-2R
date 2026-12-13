// Sets up an image over its owner's pixels and fills them.
struct Dims_1410C17E0
{
    int nChannels;
    int nWidth;
    int nHeight;
};

struct Pixels_1410C17E0
{
    char aPad0[0x10];
    void* pData;
};

void sub_00000001410C16C0(void* pThis);   // 0x00000001410C16C0
void sub_00000001410DB760(void* pDest, void* pSource, int nSize);   // 0x00000001410DB760

struct Image_1410C17E0
{
    Pixels_1410C17E0* pPixels;
};

// 0x00000001410C17E0
Image_1410C17E0* sub_00000001410C17E0(Image_1410C17E0* pImage, void* pOwner, const Dims_1410C17E0* pDims)
{
    sub_00000001410C16C0(pImage);
    if (pImage->pPixels)
    {
        void* pData = pImage->pPixels->pData;
        sub_00000001410DB760(pData, pData, pDims->nChannels * (pDims->nHeight * pDims->nWidth) * 4);
    }
    return pImage;
}
