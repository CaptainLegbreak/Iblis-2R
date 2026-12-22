// Copies a bitmap bottom row first, turning every pixel that isn't zero into one colour.
// 0x0000000140ED6220
void sub_0000000140ED6220(const unsigned int* pFrom, unsigned int nFromPitch, unsigned int* pTo, unsigned int nToPitch, unsigned int nWidth, unsigned int nHeight, unsigned int nColor)
{
    const unsigned char* pFromRow = (const unsigned char*)pFrom + nFromPitch * (nHeight - 1);
    unsigned char* pToRow = (unsigned char*)pTo + nToPitch * (nHeight - 1);
    for (unsigned int y = 0; y < nHeight; ++y)
    {
        for (unsigned int x = 0; x < nWidth; ++x)
            ((unsigned int*)pToRow)[x] = ((const unsigned int*)pFromRow)[x] ? nColor : 0;
        pFromRow -= nFromPitch;
        pToRow -= nToPitch;
    }
}
