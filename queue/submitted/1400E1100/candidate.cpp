struct Unit;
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

inline void Unpack_1400E1060(const void* pData, Header_1400E1060* pHeader)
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

extern int g_PlayerIndex;   // 0x0000000141DD2314
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
void STATLIST_SetUnitStat(Unit* pUnit, int nStat, int nValue, unsigned short nLayer);   // 0x000000014020E5D0
void sub_00000001400B2F80(void* pObject, unsigned short nFirst, unsigned short nSecond, int nThird, int nFourth, int nFifth);   // 0x00000001400B2F80
// iblis: differs the two positions are 16-bit here: the setup of the call shows the zero extension of a short argument

inline unsigned short Offset_1400E1100(unsigned char nDelta)
{
    int nValue = nDelta;
    return (unsigned short)(nValue > 0x80 ? nValue - 0x100 : nValue);
}

// Client packet handler: unpacks the 72-bit message, then sets stat 10 of the local player to the value (in 1/256ths)
// and passes the two positions, each with its signed byte offset applied, on to 0x1400B2F80.
// 0x00000001400E1100
void sub_00000001400E1100(const void* pData)
{
    Header_1400E1060 tHeader;
    Unpack_1400E1060(pData, &tHeader);
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (!pPlayer)
        return;
    STATLIST_SetUnitStat(pPlayer, 10, tHeader.nA << 8, 0);
    sub_00000001400B2F80(pPlayer, tHeader.nB, tHeader.nC, 0, (unsigned short)(tHeader.nB + Offset_1400E1100(tHeader.nD)), (unsigned short)(tHeader.nC + Offset_1400E1100(tHeader.nE)));
}
