struct Source_140120FA0
{
    unsigned short nA;                      // 0x00
    unsigned short nB;                      // 0x02
    unsigned short nC;                      // 0x04
    unsigned short nD;                      // 0x06
    unsigned char nE;                       // 0x08
    int nId;                                // 0x0C
};
#pragma pack(push, 1)
struct Nibbles_140120FA0
{
    unsigned char nLow : 4;
    unsigned char nHigh : 4;
};
struct Spot_140120FA0
{
    unsigned char nSecond;                  // 0x00
    unsigned char nFirst;                   // 0x01
};
struct Entry_140120FA0
{
    int nId;                                // 0x00
    Spot_140120FA0 tSpot;                    // 0x04
    unsigned char nE;                       // 0x06
};
struct Packet_140120FA0
{
    unsigned char nId;                      // 0x00
    int nX;                                 // 0x01
    int nY;                                 // 0x05
    unsigned char nLast;                    // 0x09
    Entry_140120FA0 aEntries[256];           // 0x0A
};
#pragma pack(pop)
void sub_0000000140120D50(void* pPacket, int nSize);   // 0x0000000140120D50

inline Spot_140120FA0 Pack_140120FA0(const Source_140120FA0& t)
{
    Spot_140120FA0 tSpot;
    tSpot.nFirst = static_cast<unsigned char>((t.nB << 4) + (t.nA & 0xF));
    tSpot.nSecond = static_cast<unsigned char>((t.nD << 4) + (t.nC & 0xF));
    return tSpot;
}

// Sends packet 0x22: two numbers and the entries, packed to seven bytes each.
// 0x0000000140120FA0
void sub_0000000140120FA0(int nX, int nY, const Source_140120FA0* pFirst, const Source_140120FA0* pLast)
{
    Packet_140120FA0 tPacket;
    tPacket.nId = 0x22;
    tPacket.nX = nX;
    tPacket.nY = nY;
    tPacket.nLast = static_cast<unsigned char>(pLast - pFirst - 1);
    Entry_140120FA0* pEntry = tPacket.aEntries;
    for (; pFirst != pLast; ++pFirst)
    {
        const Source_140120FA0 tSource = *pFirst;
        pEntry->nId = tSource.nId;
        pEntry->tSpot = Pack_140120FA0(tSource);
        pEntry->nE = tSource.nE;
        ++pEntry;
    }
    sub_0000000140120D50(&tPacket, tPacket.nLast * 7 + 17);
}
