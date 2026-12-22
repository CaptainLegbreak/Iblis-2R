struct Options_1410DB990;
void sub_00000001410DB820(const unsigned char* pSource, unsigned char* pDest, Options_1410DB990* pOptions);   // 0x00000001410DB820

struct Size_1410DB990
{
    int nWidth;
    int nHeight;
};

// Converts the color blocks of a block-compressed picture: 8 bytes a block for formats 8 and 9, and otherwise
// 16 bytes a block, whose first half (alpha) is copied.
// 0x00000001410DB990
void sub_00000001410DB990(const unsigned char* pSource, unsigned char* pDest, unsigned int nFormat, const Size_1410DB990* pSize, Options_1410DB990* pOptions)
{
    if (nFormat != 8 && nFormat != 9)
    {
        const int nWidth = pSize->nWidth;
        const unsigned int nPixels = nWidth * pSize->nHeight;
        unsigned long long nBlock = 0;
        for (unsigned int i = 0; i < nPixels; i += 16)
        {
            const unsigned char* pFromColor = &pSource[nBlock * 16 + 8];
            unsigned char* pToColor = &pDest[nBlock * 16 + 8];
            for (int j = 0; j < 2; ++j)
                ((unsigned int*)(pDest + nBlock * 16))[j] = ((const unsigned int*)(pSource + nBlock * 16))[j];
            sub_00000001410DB820(pFromColor, pToColor, pOptions);
            ++nBlock;
        }
    }
    else
    {
        const int nWidth = pSize->nWidth;
        const unsigned int nPixels = nWidth * pSize->nHeight;
        unsigned long long nBlock = 0;
        for (unsigned int i = 0; i < nPixels; i += 16)
        {
            sub_00000001410DB820(pSource + nBlock * 8, pDest + nBlock * 8, pOptions);
            ++nBlock;
        }
    }
}
