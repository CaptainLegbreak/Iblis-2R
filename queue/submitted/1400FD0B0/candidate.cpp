struct BitReader_1400FD2E0
{
    const void* pData;          // 0x00
    long long nBitCount;        // 0x08
    long long nBitPos;          // 0x10
    long long nCache;           // 0x18
    int nCacheBits;             // 0x20
};

unsigned int sub_00000001407CD480(BitReader_1400FD2E0* pReader, int nBits);   // 0x00000001407CD480

#pragma pack(push, 1)
struct Header_1400FD0B0
{
    unsigned char nVersion;     // 0x00
    unsigned short nA;          // 0x01
    unsigned short nB;          // 0x03
    unsigned short nC;          // 0x05
    unsigned short nD;          // 0x07
    unsigned short nE;          // 0x09
    unsigned char nF;           // 0x0B
    unsigned char nG;           // 0x0C
    unsigned int nH;            // 0x0D
};
#pragma pack(pop)

// Unpacks a 136-bit packed header into its fields.
// 0x00000001400FD0B0
void sub_00000001400FD0B0(const void* pData, Header_1400FD0B0* pHeader)
{
    BitReader_1400FD2E0 tReader;
    tReader.pData = pData;
    tReader.nBitCount = 136;
    tReader.nBitPos = 0;
    tReader.nCache = 0;
    tReader.nCacheBits = 0;
    pHeader->nVersion = (unsigned char)sub_00000001407CD480(&tReader, 8);
    pHeader->nA = (unsigned short)sub_00000001407CD480(&tReader, 15);
    pHeader->nB = (unsigned short)sub_00000001407CD480(&tReader, 15);
    pHeader->nC = (unsigned short)sub_00000001407CD480(&tReader, 15);
    pHeader->nD = (unsigned short)sub_00000001407CD480(&tReader, 16);
    pHeader->nE = (unsigned short)sub_00000001407CD480(&tReader, 16);
    pHeader->nF = (unsigned char)sub_00000001407CD480(&tReader, 8);
    pHeader->nG = (unsigned char)sub_00000001407CD480(&tReader, 8);
    pHeader->nH = sub_00000001407CD480(&tReader, 32);
}
