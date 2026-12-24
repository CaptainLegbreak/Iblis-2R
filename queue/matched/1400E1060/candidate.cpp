struct BitReader_1400E1060
{
    const void* pData;          // 0x00
    long long nBitCount;        // 0x08
    long long nBitPos;          // 0x10
    long long nCache;           // 0x18
    int nCacheBits;             // 0x20
};

unsigned int sub_000000014075C540(BitReader_1400E1060* pReader, int nBits);   // 0x000000014075C540

#pragma pack(push, 1)
struct Header_1400E1060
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
// 0x00000001400E1060
void sub_00000001400E1060(const void* pData, Header_1400E1060* pHeader)
{
    BitReader_1400E1060 tReader;
    tReader.pData = pData;
    tReader.nBitCount = 72;
    tReader.nBitPos = 0;
    tReader.nCache = 0;
    tReader.nCacheBits = 0;
    pHeader->nVersion = (unsigned char)sub_000000014075C540(&tReader, 8);
    pHeader->nA = (unsigned short)sub_000000014075C540(&tReader, 15);
    pHeader->nB = (unsigned short)sub_000000014075C540(&tReader, 16);
    pHeader->nC = (unsigned short)sub_000000014075C540(&tReader, 16);
    pHeader->nD = (unsigned char)sub_000000014075C540(&tReader, 8);
    pHeader->nE = (unsigned char)sub_000000014075C540(&tReader, 8);
}
