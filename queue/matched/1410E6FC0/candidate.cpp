// Undoes a vertical (up) predictor on rows of floats in place: from the second row on, every value gets the value
// above it added. nStride is the distance between rows in bytes.

// 0x00000001410E6FC0
void sub_00000001410E6FC0(float* pData, unsigned int nWidth, unsigned int nStride, unsigned int nRows)
{
    float* pPrevious = pData;
    float* pRow = (float*)((char*)pData + nStride);
    for (unsigned int nRow = 1; nRow < nRows; ++nRow)
    {
        for (unsigned int i = 0; i < nWidth; ++i)
            pRow[i] = pPrevious[i] + pRow[i];
        pPrevious = pRow;
        pRow = (float*)((char*)pRow + nStride);
    }
}
