struct Stream_141008170
{
    const unsigned char* pData;             // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    const int& operator[](unsigned int i) const { return *(const int*)(pData + nStride * i); }
};

// Goes from the first stream's values to the second's, each element by its own part of the way.
// 0x0000000141008170
bool sub_0000000141008170(int* pOut, const Stream_141008170& tFrom, const Stream_141008170& tTo, const unsigned int* pIndices, const float* pParts, unsigned int nCount)
{
    for (unsigned int i = 0; i < nCount; ++i)
    {
        const unsigned int n = pIndices[i];
        const int nFrom = tFrom[n];
        const int nTo = tTo[n];
        pOut[i] = (int)(nFrom + (nTo - nFrom) * pParts[i]);
    }
    return true;
}
