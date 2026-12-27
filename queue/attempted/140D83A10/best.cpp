extern "C" unsigned char _BitScanReverse(unsigned long* pIndex, unsigned long nMask);
#pragma intrinsic(_BitScanReverse)

struct BitReader_140D83460
{
    unsigned int* pWords;                  // 0x00
    unsigned int nCapacity;                 // 0x08 (words)
    unsigned int nWords;                    // 0x0C (complete words in the buffer)
    unsigned int nTailBytes;                    // 0x10 (bytes in the incomplete word at the tail)
    unsigned int nConsumed;            // 0x14
    unsigned int nBitsInWord;             // 0x18 (within the word at nConsumed)
    unsigned int nReadCrc16;                // 0x1C
    unsigned int nCrc16Align;               // 0x20 (bits of the current word already in the CRC)
};

int sub_0000000140D83460(BitReader_140D83460* pReader);   // 0x0000000140D83460

void sub_0000000140D833A0(BitReader_140D83460* pReader, unsigned int nWord);   // 0x0000000140D833A0

inline unsigned int CountLeadingZeros(unsigned int nValue)
{
    unsigned long nIndex;
    _BitScanReverse(&nIndex, nValue);
    return nIndex ^ 31U;
}

// Counts the zero bits up to the next set bit (FLAC's unary code) and moves past both; false when the client runs dry.
// 0x0000000140D83A10
int sub_0000000140D83A10(BitReader_140D83460* pReader, unsigned int* __restrict pValue)
{
    unsigned int i;
    *pValue = 0;
    while (1)
    {
        while (pReader->nConsumed < pReader->nWords)
        {
            const unsigned int nBits = pReader->pWords[pReader->nConsumed] << pReader->nBitsInWord;
            if (nBits)
            {
                i = CountLeadingZeros(nBits);
                *pValue += i;
                i++;
                pReader->nBitsInWord += i;
                if (pReader->nBitsInWord >= 32)
                {
                    sub_0000000140D833A0(pReader, pReader->pWords[pReader->nConsumed]);
                    pReader->nConsumed++;
                    pReader->nBitsInWord = 0;
                }
                return 1;
            }
            else
            {
                *pValue += 32 - pReader->nBitsInWord;
                sub_0000000140D833A0(pReader, pReader->pWords[pReader->nConsumed]);
                pReader->nConsumed++;
                pReader->nBitsInWord = 0;
            }
        }
        // The bytes of a last, incomplete word.
        if (pReader->nTailBytes * 8 > pReader->nBitsInWord)
        {
            const unsigned int nEnd = pReader->nTailBytes * 8;
            const unsigned int nBits = (pReader->pWords[pReader->nConsumed] & (0xFFFFFFFFu << (32 - nEnd))) << pReader->nBitsInWord;
            if (nBits)
            {
                i = CountLeadingZeros(nBits);
                *pValue += i;
                i++;
                pReader->nBitsInWord += i;
                return 1;
            }
            else
            {
                *pValue += nEnd - pReader->nBitsInWord;
                pReader->nBitsInWord = nEnd;
            }
        }
        if (!sub_0000000140D83460(pReader))
            return 0;
    }
}
