struct BitStream_140D837B0
{
    char unk0x00[0x18];
    unsigned int nBitPos;
};

int sub_0000000140D83580(BitStream_140D837B0* pStream, unsigned int* pValue, unsigned int nBits);   // 0x0000000140D83580
int sub_0000000140D83850(BitStream_140D837B0* pStream, unsigned int nBytes);                        // 0x0000000140D83850

// Skips nBits bits: reads up to the next byte boundary, skips whole bytes, then reads the rest.
// 0x0000000140D837B0
int sub_0000000140D837B0(BitStream_140D837B0* pStream, unsigned int nBits)
{
    unsigned int nValue;
    unsigned int nOffset = pStream->nBitPos & 7;
    if (nOffset)
    {
        unsigned int nCount = nBits;
        if (8 - nOffset < nBits)
            nCount = 8 - nOffset;
        if (!sub_0000000140D83580(pStream, &nValue, nCount))
            return 0;
        nBits -= nCount;
    }

    if (nBits >> 3)
    {
        if (!sub_0000000140D83850(pStream, nBits >> 3))
            return 0;
        nBits &= 7;
    }

    if (nBits && !sub_0000000140D83580(pStream, &nValue, nBits))
        return 0;

    return 1;
}
