extern const unsigned int g_00000001415CE010[256];   // 0x00000001415CE010

struct BitReader_140D83460
{
    unsigned int* pBuffer;                  // 0x00
    unsigned int nCapacity;                 // 0x08 (words)
    unsigned int nWords;                    // 0x0C (complete words in the buffer)
    unsigned int nBytes;                    // 0x10 (bytes in the incomplete word at the tail)
    unsigned int nConsumedWords;            // 0x14
    unsigned int nConsumedBits;             // 0x18 (within the word at nConsumedWords)
    unsigned int nReadCrc16;                // 0x1C
    unsigned int nCrc16Align;               // 0x20 (bits of the current word already in the CRC)
};

#define CRC16_UPDATE(data, crc) ((((crc) << 8) & 0xffff) ^ g_00000001415CE010[((crc) >> 8) ^ (data)])

// Adds the rest of a consumed word to the running CRC-16.
// __restrict: the original moves the store to nCrc16Align above the last table read, so the link knew the reader is not the table.
// 0x0000000140D833A0
void sub_0000000140D833A0(BitReader_140D83460* __restrict pReader, unsigned int nWord)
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
