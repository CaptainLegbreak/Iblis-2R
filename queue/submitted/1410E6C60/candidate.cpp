// Undoes a vertical delta filter: every row after the first gets the row above it added byte by byte.
// 0x00000001410E6C60
void sub_00000001410E6C60(unsigned char* pData, unsigned int nWidth, unsigned int nStride, unsigned int nRows)
{
    unsigned char* pPrevious = pData;
    unsigned char* pRow = pData + nStride;
    for (unsigned int y = 1; y < nRows; ++y)
    {
        for (unsigned int x = 0; x < nWidth; ++x)
            pRow[x] += pPrevious[x];
        pPrevious = pRow;
        pRow += nStride;
    }
}
