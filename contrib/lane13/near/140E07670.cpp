extern const unsigned int g_00000001416B5FC0[256];   // 0x00000001416B5FC0

struct Crc_140E07670
{
    char _unk0x00[0x1C];
    unsigned int nCrc;                  // 0x1C
    int nBits;                          // 0x20
};

// 0x0000000140E07670
void sub_0000000140E07670(Crc_140E07670* self, unsigned int nData)
{
    unsigned int nCrc = self->nCrc;
    switch (self->nBits)
    {
    case 0:
        nCrc = ((nCrc & 0xFF) << 8) ^ g_00000001416B5FC0[((unsigned long long)nCrc >> 8) ^ ((unsigned long long)nData >> 24)];
    case 8:
        nCrc = ((nCrc & 0xFF) << 8) ^ g_00000001416B5FC0[(((unsigned long long)nData >> 8 & 0xFF00) ^ nCrc) >> 8];
    case 16:
        nCrc = ((nCrc & 0xFF) << 8) ^ g_00000001416B5FC0[(((unsigned long long)nData & 0xFF00) ^ nCrc) >> 8];
    case 24:
        {
            unsigned long long nIndex = ((unsigned long long)nCrc >> 8) ^ ((unsigned long long)nData & 0xFF);
            
            nCrc = ((nCrc & 0xFF) << 8) ^ g_00000001416B5FC0[nIndex];
self->nBits = 0;
        }
        self->nCrc = nCrc;
        return;
    default:
        break;
    }
    self->nBits = 0;
}
