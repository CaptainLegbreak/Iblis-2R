// The table of the CRC-16 with polynomial 0x8005, most significant bit first.
struct Crc16Table_140D833A0
{
    unsigned int an[256];

    constexpr Crc16Table_140D833A0() : an()
    {
        for (unsigned int i = 0; i < 256; ++i)
        {
            unsigned int n = i << 8;
            for (int nBit = 0; nBit < 8; ++nBit)
                n = ((n << 1) ^ ((n & 0x8000) != 0 ? 0x8005 : 0)) & 0xFFFF;
            an[i] = n;
        }
    }
};
static constexpr Crc16Table_140D833A0 g_tCrc16Table;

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

#define CRC16_UPDATE(data, crc) ((((crc) << 8) & 0xffff) ^ g_tCrc16Table.an[((crc) >> 8) ^ (data)])

int sub_0000000140D83460(BitReader_140D83460* pReader);   // 0x0000000140D83460

// Copied in: its body tells the compiler which registers the call leaves alone.
// Adds the rest of a consumed word to the running CRC-16.
// 0x0000000140D833A0
static __declspec(noinline) void sub_0000000140D833A0(BitReader_140D83460* pReader, unsigned int nWord)
{
    unsigned int nCrc = pReader->nReadCrc16;
    switch (pReader->nCrc16Align)
    {
    case 0:
        nCrc = CRC16_UPDATE((unsigned int)(nWord >> 24), nCrc);
    case 8:
        nCrc = CRC16_UPDATE((unsigned int)((nWord >> 16) & 0xff), nCrc);
    case 16:
        nCrc = CRC16_UPDATE((unsigned int)((nWord >> 8) & 0xff), nCrc);
    case 24:
        nCrc = CRC16_UPDATE((unsigned int)(nWord & 0xff), nCrc);
        pReader->nReadCrc16 = nCrc;
    }
    pReader->nCrc16Align = 0;
}

// Reads up to 32 bits from the FLAC bit reader, most significant bit first; false when the client runs dry.
// 0x0000000140D83580
int sub_0000000140D83580(BitReader_140D83460* pReader, unsigned int* pValue, unsigned int nBits)
{
    if (nBits == 0)
    {
        *pValue = 0;
        return 1;
    }

    while ((pReader->nWords - pReader->nConsumed) * 32 + pReader->nTailBytes * 8 - pReader->nBitsInWord < nBits)
    {
        if (!sub_0000000140D83460(pReader))
            return 0;
    }

    if (pReader->nConsumed < pReader->nWords)
    {
        if (pReader->nBitsInWord)
        {
            const unsigned int nLeft = 32 - pReader->nBitsInWord;
            const unsigned int nWord = pReader->pWords[pReader->nConsumed];
            if (nBits < nLeft)
            {
                *pValue = (nWord & (0xFFFFFFFFu >> pReader->nBitsInWord)) >> (nLeft - nBits);
                pReader->nBitsInWord += nBits;
                return 1;
            }
            *pValue = nWord & (0xFFFFFFFFu >> pReader->nBitsInWord);
            nBits -= nLeft;
            sub_0000000140D833A0(pReader, nWord);
            pReader->nConsumed++;
            pReader->nBitsInWord = 0;
            if (nBits)
            {
                *pValue <<= nBits;
                *pValue |= pReader->pWords[pReader->nConsumed] >> (32 - nBits);
                pReader->nBitsInWord = nBits;
            }
            return 1;
        }
        else
        {
            const unsigned int nWord = pReader->pWords[pReader->nConsumed];
            if (nBits < 32)
            {
                *pValue = nWord >> (32 - nBits);
                pReader->nBitsInWord = nBits;
                return 1;
            }
            *pValue = nWord;
            sub_0000000140D833A0(pReader, nWord);
            pReader->nConsumed++;
            return 1;
        }
    }
    else
    {
        if (pReader->nBitsInWord)
        {
            *pValue = (pReader->pWords[pReader->nConsumed] & (0xFFFFFFFFu >> pReader->nBitsInWord)) >> (32 - pReader->nBitsInWord - nBits);
            pReader->nBitsInWord += nBits;
            return 1;
        }
        else
        {
            *pValue = pReader->pWords[pReader->nConsumed] >> (32 - nBits);
            pReader->nBitsInWord += nBits;
            return 1;
        }
    }
}
