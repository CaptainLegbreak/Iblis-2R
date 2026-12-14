struct BitWriter_1407CD3B0
{
    unsigned char* pCurrent;                // 0x00, the byte being filled
    unsigned long long nCapacityBits;       // 0x08
    long long nBytePos;                     // 0x10
    unsigned long long nBitPos;             // 0x18
    int bFull;                              // 0x20
};
extern const int g_000000014165AC38[];   // 0x000000014165AC38

// Writes the low nBits of nValue, least significant first; when they don't fit, it marks the buffer full and moves
// to its end instead.
// 0x00000001407CD3B0
void sub_00000001407CD3B0(BitWriter_1407CD3B0* pWriter, int nValue, unsigned long long nBits)
{
    if (pWriter->nBytePos * 8 + pWriter->nBitPos + nBits > pWriter->nCapacityBits)
    {
        pWriter->nBytePos = static_cast<int>(pWriter->nCapacityBits >> 3);
        pWriter->nBitPos = 0;
        pWriter->bFull = 1;
        return;
    }

    if (!pWriter->nBitPos)
        *pWriter->pCurrent = 0;

    while (nBits)
    {
        unsigned long long nFree = 8 - pWriter->nBitPos;
        unsigned long long nCount = nFree <= nBits ? nFree : nBits;
        *pWriter->pCurrent |= static_cast<unsigned char>((g_000000014165AC38[nCount] & nValue) << pWriter->nBitPos);
        pWriter->nBitPos += nCount;
        if (pWriter->nBitPos != 8)
            return;
        ++pWriter->nBytePos;
        unsigned char* pNext = pWriter->pCurrent + 1;
        pWriter->pCurrent = pNext;
        pWriter->nBitPos = 0;
        if (static_cast<unsigned long long>(pWriter->nBytePos * 8) < pWriter->nCapacityBits)
            *pNext = 0;
        nValue >>= nCount;
        nBits -= nCount;
    }
}
