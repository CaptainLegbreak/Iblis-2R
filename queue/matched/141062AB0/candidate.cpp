// Undoes a vertical delta filter on 16-bit samples: every row after the first gets the row above it added
// sample by sample (the stride is in bytes).
// 0x0000000141062AB0
void sub_0000000141062AB0(unsigned char* pData, unsigned int nWidth, unsigned int nStride, unsigned int nRows)
{
    unsigned char* pPrevious = pData;
    unsigned char* pRow = pData + nStride;
    for (unsigned int y = 1; y < nRows; ++y)
    {
        for (unsigned int x = 0; x < nWidth; ++x)
            ((unsigned short*)pRow)[x] += ((unsigned short*)pPrevious)[x];
        pPrevious = pRow;
        pRow += nStride;
    }
}
