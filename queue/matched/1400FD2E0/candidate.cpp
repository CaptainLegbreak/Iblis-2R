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
struct Header_1400FD2E0
{
    unsigned char nVersion;     // 0x00
    unsigned short nA;          // 0x01
    unsigned short nB;          // 0x03
    unsigned short nC;          // 0x05
    unsigned char nD;           // 0x07
    unsigned char nE;           // 0x08
};
#pragma pack(pop)

// Unpacks a 72-bit packed header into its fields.
// 0x00000001400FD2E0
void sub_00000001400FD2E0(const void* pData, Header_1400FD2E0* pHeader)
{
    BitReader_1400FD2E0 tReader;
    tReader.pData = pData;
    tReader.nBitCount = 72;
    tReader.nBitPos = 0;
    tReader.nCache = 0;
    tReader.nCacheBits = 0;
    pHeader->nVersion = (unsigned char)sub_00000001407CD480(&tReader, 8);
    pHeader->nA = (unsigned short)sub_00000001407CD480(&tReader, 15);
    pHeader->nB = (unsigned short)sub_00000001407CD480(&tReader, 16);
    pHeader->nC = (unsigned short)sub_00000001407CD480(&tReader, 16);
    pHeader->nD = (unsigned char)sub_00000001407CD480(&tReader, 8);
    pHeader->nE = (unsigned char)sub_00000001407CD480(&tReader, 8);
}
