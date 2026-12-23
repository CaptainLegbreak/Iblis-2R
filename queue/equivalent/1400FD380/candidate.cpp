struct Unit;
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

inline void Unpack_1400FD2E0(const void* pData, Header_1400FD2E0* pHeader)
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

extern int g_PlayerIndex;   // 0x0000000141EBE5EC
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
void sub_0000000140254410(Unit* p, int stat, int value, unsigned short layer);   // 0x0000000140254410
void sub_00000001400CA530(void* pObject, int nFirst, int nSecond, int nThird, int nFourth, int nFifth);   // 0x00000001400CA530

inline unsigned short Offset_1400FD380(unsigned char nDelta)
{
    int nValue = nDelta;
    return (unsigned short)(nValue > 0x80 ? nValue - 0x100 : nValue);
}

// Client packet handler: unpacks the 72-bit message, then sets stat 10 of the local player to the value (in 1/256ths)
// and passes the two positions, each with its signed byte offset applied, on to 0x1400CA530.
// 0x00000001400FD380
void sub_00000001400FD380(const void* pData)
{
    Header_1400FD2E0 tHeader;
    Unpack_1400FD2E0(pData, &tHeader);
    Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    if (!pPlayer)
        return;
    sub_0000000140254410(pPlayer, 10, tHeader.nA << 8, 0);
    sub_00000001400CA530(pPlayer, tHeader.nB, tHeader.nC, 0, (unsigned short)(tHeader.nB + Offset_1400FD380(tHeader.nD)), (unsigned short)(tHeader.nC + Offset_1400FD380(tHeader.nE)));
}
