extern const char g_00000001416A9258[];   // 0x00000001416A9258  "0123456789abcdef"

// Writes the input bytes as lowercase hex into the output buffer, NUL-terminated, as far as it fits.
// Returns the number of hex digits the whole input needs. On a short buffer the output is left empty.
// 0x0000000140BC60B0
unsigned long long sub_0000000140BC60B0(char* pOut, unsigned long long nOutSize, const unsigned char* pIn, unsigned long long nInSize)
{
    unsigned long long nNeeded = nInSize * 2;
    if (!pOut || !nOutSize)
        return nNeeded;
    char* pCursor = pOut;
    char* pEnd = pOut + nOutSize - 1;
    if (pCursor < pEnd)
    {
        const unsigned char* pSrc = pIn;
        do
        {
            if ((unsigned long long)(pSrc - pIn) >= nInSize)
                break;
            if (pEnd - pCursor < 2)
                break;
            pCursor[0] = g_00000001416A9258[*pSrc >> 4];
            pCursor[1] = g_00000001416A9258[*pSrc & 0xF];
            ++pSrc;
            pCursor += 2;
        } while (pCursor < pEnd);
    }
    if (pCursor != pOut + nNeeded)
        *pOut = 0;
    else
        *pCursor = 0;
    return nNeeded;
}
