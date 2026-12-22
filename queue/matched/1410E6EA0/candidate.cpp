// Undoes a vertical delta filter on 32-bit samples: every row after the first gets the row above it added
// sample by sample (the stride is in bytes).
// 0x00000001410E6EA0
void sub_00000001410E6EA0(unsigned char* pData, unsigned int nWidth, unsigned int nStride, unsigned int nRows)
{
    unsigned char* pPrevious = pData;
    unsigned char* pRow = pData + nStride;
    for (unsigned int y = 1; y < nRows; ++y)
    {
        for (unsigned int x = 0; x < nWidth; ++x)
            ((unsigned int*)pRow)[x] += ((unsigned int*)pPrevious)[x];
        pPrevious = pRow;
        pRow += nStride;
    }
}
