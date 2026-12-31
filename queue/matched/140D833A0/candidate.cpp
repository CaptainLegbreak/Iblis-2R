// Takes the pending bits of the 32-bit word that is being written into the CRC-16 (polynomial 0x8005) of a frame.
struct BitWriter_140D833A0
{
    char _unk0x00[0x1C];
    unsigned int nCrc16;                    // 0x1C
    int nCrc16Align;                        // 0x20  bits of the word that the CRC has already
};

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

#define CRC16_UPDATE(n, nCrc) ((((nCrc) << 8) & 0xFFFF) ^ g_tCrc16Table.an[((nCrc) >> 8) ^ (n)])

// 0x0000000140D833A0
void sub_0000000140D833A0(BitWriter_140D833A0* pWriter, unsigned int nWord)
{
    unsigned int nCrc = pWriter->nCrc16;
    switch (pWriter->nCrc16Align)
    {
    case 0: nCrc = CRC16_UPDATE(nWord >> 24, nCrc);
    case 8: nCrc = CRC16_UPDATE((nWord >> 16) & 0xFF, nCrc);
    case 16: nCrc = CRC16_UPDATE((nWord >> 8) & 0xFF, nCrc);
    case 24: pWriter->nCrc16 = CRC16_UPDATE(nWord & 0xFF, nCrc);
    }
    pWriter->nCrc16Align = 0;
}
