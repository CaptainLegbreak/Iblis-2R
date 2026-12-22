struct BitWriter_1407CD3B0
{
    unsigned char* pCurrent;                // 0x00, the byte being filled
    unsigned long long nCapacityBits;       // 0x08
    long long nBytePos;                     // 0x10
    unsigned long long nBitPos;             // 0x18
    int bFull;                              // 0x20
};
extern const int g_000000014165AC38[];   // 0x000000014165AC38

// The parameter is a small class of its own: that decides which register it is kept in.
struct Writer_1407CD3B0
{
    BitWriter_1407CD3B0* pWriter;
    Writer_1407CD3B0(BitWriter_1407CD3B0* pWriterIn) : pWriter(pWriterIn) {}
};

// Writes the low nBits of nValue, least significant first; when they don't fit, it marks the buffer full and moves
// to its end instead.
// 0x00000001407CD3B0
void sub_00000001407CD3B0(Writer_1407CD3B0 tWriter, int nValue, unsigned long long nBits)
{
    if (tWriter.pWriter->nBytePos * 8 + tWriter.pWriter->nBitPos + nBits > tWriter.pWriter->nCapacityBits)
    {
        tWriter.pWriter->nBytePos = static_cast<int>(tWriter.pWriter->nCapacityBits >> 3);
        tWriter.pWriter->nBitPos = 0;
        tWriter.pWriter->bFull = 1;
        return;
    }

    if (!tWriter.pWriter->nBitPos)
        *tWriter.pWriter->pCurrent = 0;

    while (nBits)
    {
        unsigned long long nFree = 8 - tWriter.pWriter->nBitPos;
        unsigned long long nCount = nFree <= nBits ? nFree : nBits;
        *tWriter.pWriter->pCurrent |= static_cast<unsigned char>((g_000000014165AC38[nCount] & nValue) << tWriter.pWriter->nBitPos);
        tWriter.pWriter->nBitPos += nCount;
        if (tWriter.pWriter->nBitPos != 8)
            return;
        ++tWriter.pWriter->nBytePos;
        unsigned char* pNext = tWriter.pWriter->pCurrent + 1;
        tWriter.pWriter->pCurrent = pNext;
        tWriter.pWriter->nBitPos = 0;
        if (static_cast<unsigned long long>(tWriter.pWriter->nBytePos * 8) < tWriter.pWriter->nCapacityBits)
            *pNext = 0;
        nValue >>= nCount;
        nBits -= nCount;
    }
}
