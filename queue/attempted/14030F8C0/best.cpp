#include <algorithm>

struct Target_140313930
{
    int nId;                                // 0x000
};

struct StringRange_140313930
{
    const char* pBegin;                     // 0x00
    const char* pEnd;                       // 0x08
};

struct IEventSink_140313930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_140313930* pName);
};
extern char g_0000000141915830[];   // 0x0000000141915830
void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0

struct BitWriter_14075C470
{
    unsigned char* pCurrent;                // 0x00, the byte being filled
    unsigned long long nCapacityBits;       // 0x08
    long long nBytePos;                     // 0x10
    unsigned long long nBitPos;             // 0x18
    int bFull;                              // 0x20

    BitWriter_14075C470(void* pData, unsigned long long nBytes)
        : pCurrent(static_cast<unsigned char*>(pData)), nCapacityBits(nBytes * 8), nBytePos(0), nBitPos(0), bFull(0)
    {
    }
};
extern const int g_0000000141578E90[];   // 0x0000000141578E90

inline void WriteBits(BitWriter_14075C470* pWriter, int nValue, size_t nBitsIn)
{
    size_t nBits = nBitsIn;
    if (pWriter->nBytePos * 8 + pWriter->nBitPos + nBits > pWriter->nCapacityBits)
    {
        pWriter->nBytePos = static_cast<int>(pWriter->nCapacityBits / 8);
        pWriter->nBitPos = 0;
        pWriter->bFull = 1;
        return;
    }

    if (!pWriter->nBitPos)
        *pWriter->pCurrent = 0;

    if (nBits) do
    {
        size_t n = 8 - pWriter->nBitPos;
        if (n > nBits)
            n = nBits;
        *pWriter->pCurrent |= (unsigned char)((g_0000000141578E90[n] & nValue) << pWriter->nBitPos);
        pWriter->nBitPos += n;
        if (pWriter->nBitPos != 8)
            break;
        ++pWriter->pCurrent;
        ++pWriter->nBytePos;
        pWriter->nBitPos = 0;
        if (8 * pWriter->nBytePos < pWriter->nCapacityBits)
            *pWriter->pCurrent = 0;
        nValue >>= n;
        nBits -= n;
    } while (nBits);
}

#pragma pack(push, 1)
struct Packet_14030F8C0
{
    unsigned char nHeader;                  // 0x00
    int nUnitId;                            // 0x01
    int nValue;                             // 0x05
    unsigned char aBits[1];                 // 0x09
    unsigned char n0A;                      // 0x0A
    unsigned char n0B;                      // 0x0B
};
#pragma pack(pop)

template <class T>
inline void SendPacket(Target_140313930* pTarget, T& tPacket)
{
    if (!pTarget)
        return;
    sub_00000001403147B0(pTarget);
    StringRange_140313930 tRange = {reinterpret_cast<const char*>(&tPacket), reinterpret_cast<const char*>(&tPacket) + sizeof(tPacket)};
    reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pTarget->nId, &tRange);
}

// Sends packet 0xAD: two ints, a byte that holds two 3-bit numbers and two flags, and two bytes.
// 0x000000014030F8C0
void sub_000000014030F8C0(Target_140313930* pTarget, int nUnitId, int nFirst, int nValue, int nSecond, unsigned char n0A, int bFirst, int bSecond, unsigned char n0B)
{
    Packet_14030F8C0 tPacket = {};
    tPacket.nHeader = 0xAD;
    tPacket.nUnitId = nUnitId;
    tPacket.nValue = nValue;
    BitWriter_14075C470 tWriter(tPacket.aBits, sizeof(tPacket.aBits));
    WriteBits(&tWriter, nFirst, 3);
    WriteBits(&tWriter, nSecond, 3);
    WriteBits(&tWriter, bFirst, 1);
    WriteBits(&tWriter, bSecond, 1);
    tPacket.n0A = n0A;
    tPacket.n0B = n0B;
    SendPacket(pTarget, tPacket);
}
