// Converts an image of 32-bit integers to floats, last row first; pitches are in pixels.
// 0x0000000140ED6A10
void sub_0000000140ED6A10(const int* pSource, unsigned int nSourcePitch, float* pDest, unsigned int nDestPitch, unsigned int nWidth, unsigned int nHeight)
{
    const int* pFrom = (const int*)((const char*)pSource + (nHeight - 1) * nSourcePitch);
    float* pTo = (float*)((char*)pDest + (nHeight - 1) * nDestPitch);
    for (unsigned int y = 0; y < nHeight; ++y)
    {
        for (unsigned int x = 0; x < nWidth; ++x)
            pTo[x] = (float)pFrom[x];
        pFrom = (const int*)((const char*)pFrom - nSourcePitch);
        pTo = (float*)((char*)pTo - nDestPitch);
    }
}
