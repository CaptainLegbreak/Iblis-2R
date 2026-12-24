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
struct Header_1400E0BC0
{
    unsigned char nVersion;     // 0x00
    unsigned short nA;          // 0x01
    unsigned short nB;          // 0x03
    unsigned short nC;          // 0x05
    unsigned char nD;           // 0x07
    unsigned char nE;           // 0x08
    unsigned short nF;          // 0x09
    unsigned short nG;          // 0x0B
    unsigned char nH;           // 0x0D
    unsigned char nI;           // 0x0E
    unsigned int nJ;            // 0x0F
};
#pragma pack(pop)

// Unpacks a 152-bit packed header into its fields.
// 0x00000001400E0BC0
void sub_00000001400E0BC0(const void* pData, Header_1400E0BC0* pHeader)
{
    BitReader_1400E1060 tReader;
    tReader.pData = pData;
    tReader.nBitCount = 152;
    tReader.nBitPos = 0;
    tReader.nCache = 0;
    tReader.nCacheBits = 0;
    pHeader->nVersion = (unsigned char)sub_000000014075C540(&tReader, 8);
    pHeader->nA = (unsigned short)sub_000000014075C540(&tReader, 15);
    pHeader->nB = (unsigned short)sub_000000014075C540(&tReader, 15);
    pHeader->nC = (unsigned short)sub_000000014075C540(&tReader, 15);
    pHeader->nD = (unsigned char)sub_000000014075C540(&tReader, 7);
    pHeader->nE = (unsigned char)sub_000000014075C540(&tReader, 7);
    pHeader->nF = (unsigned short)sub_000000014075C540(&tReader, 16);
    pHeader->nG = (unsigned short)sub_000000014075C540(&tReader, 16);
    pHeader->nH = (unsigned char)sub_000000014075C540(&tReader, 8);
    pHeader->nI = (unsigned char)sub_000000014075C540(&tReader, 8);
    pHeader->nJ = sub_000000014075C540(&tReader, 32);
}
