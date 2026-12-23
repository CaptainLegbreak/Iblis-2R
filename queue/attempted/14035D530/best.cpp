#include <emmintrin.h>

struct D2UnitStrc
{
    char _unk0x00[0x08];
    unsigned int dwUnitId;                  // 0x08
};

struct BitWriter_1407CD3B0
{
    unsigned char* pCurrent;                // 0x00, the byte being filled
    unsigned long long nCapacityBits;       // 0x08
    long long nBytePos;                     // 0x10
    unsigned long long nBitPos;             // 0x18
    int bFull;                              // 0x20
};

struct StringRange_14035EB80
{
    const char* pBegin;                     // 0x00
    const char* pEnd;                       // 0x08
};

struct IEventSink_14035EB80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_14035EB80* pData);
};

struct Target_14035EB80
{
    int nId;                                // 0x00
};

struct D2GSPacketSrv3E
{
    unsigned char nHeader;                  // 0x00
    unsigned char nSize;                    // 0x01
    unsigned char aBuffer[32];              // 0x02
};

extern const int g_000000014165AC38[];   // 0x000000014165AC38

// Writes the low nBits of nValue, least significant first; when they don't fit, it marks the buffer full and moves
// to its end instead.
// 0x00000001407CD3B0
static __declspec(noinline) void sub_00000001407CD3B0(BitWriter_1407CD3B0* pWriter, int nValue, unsigned long long nBits)
{
    if (pWriter->nBytePos * 8 + pWriter->nBitPos + nBits > pWriter->nCapacityBits)
    {
        pWriter->nBytePos = static_cast<int>(pWriter->nCapacityBits >> 3);
        pWriter->nBitPos = 0;
        pWriter->bFull = 1;
        return;
    }

    if (!pWriter->nBitPos)
        *pWriter->pCurrent = 0;

    while (nBits)
    {
        unsigned long long nFree = 8 - pWriter->nBitPos;
        unsigned long long nCount = nFree <= nBits ? nFree : nBits;
        *pWriter->pCurrent |= static_cast<unsigned char>((g_000000014165AC38[nCount] & nValue) << pWriter->nBitPos);
        pWriter->nBitPos += nCount;
        if (pWriter->nBitPos != 8)
            return;
        ++pWriter->nBytePos;
        unsigned char* pNext = pWriter->pCurrent + 1;
        pWriter->pCurrent = pNext;
        pWriter->nBitPos = 0;
        if (static_cast<unsigned long long>(pWriter->nBytePos * 8) < pWriter->nCapacityBits)
            *pNext = 0;
        nValue >>= nCount;
        nBits -= nCount;
    }
}

extern char g_0000000141A04A30[];   // 0x0000000141A04A30
void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline void BITMANIP_Initialize(BitWriter_1407CD3B0* pWriter, unsigned char* pBuffer, unsigned long long nSize)
{
    pWriter->pCurrent = pBuffer;
    // non-original: written as one, the way the original stores its two constants
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&pWriter->nCapacityBits), _mm_set_epi64x(0, 8 * nSize));
    pWriter->nBitPos = 0;
    pWriter->bFull = 0;
}

inline unsigned long long BITMANIP_GetSize(const BitWriter_1407CD3B0* pWriter)
{
    return pWriter->nBitPos ? pWriter->nBytePos + 1 : pWriter->nBytePos;
}

inline void SCMD_WriteVariableValue(BitWriter_1407CD3B0* pWriter, unsigned int nValue)
{
    if (nValue < 0x100)
    {
        sub_00000001407CD3B0(pWriter, 0, 1);
        sub_00000001407CD3B0(pWriter, nValue, 8);
    }
    else
    {
        sub_00000001407CD3B0(pWriter, 1, 1);
        if (nValue < 0x10000)
        {
            sub_00000001407CD3B0(pWriter, 0, 1);
            sub_00000001407CD3B0(pWriter, nValue, 16);
        }
        else
        {
            sub_00000001407CD3B0(pWriter, 1, 1);
            sub_00000001407CD3B0(pWriter, nValue, 32);
        }
    }
}

inline void D2GAME_PACKETS_SendPacket(Target_14035EB80* pTarget, const void* pPacket, unsigned long long nSize)
{
    if (pTarget)
    {
        sub_000000014035FA10(pTarget);
        StringRange_14035EB80 tRange = { static_cast<const char*>(pPacket), static_cast<const char*>(pPacket) + nSize };
        reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pTarget->nId, &tRange);
    }
}

// Sends one stat of an item to a client (packet 0x3E), each value in as few bits as it needs.
// After Iblis-Codex's D2GAME_PACKETS_SendPacket0x3E.
// 0x000000014035D530
void D2GAME_PACKETS_SendPacket0x3E(Target_14035EB80* pTarget, D2UnitStrc* pItem, int nUnused, int nStatId, unsigned int nValue, unsigned short nStatLayer)
{
    BitWriter_1407CD3B0 tWriter;
    D2GSPacketSrv3E tPacket = {};
    tPacket.nHeader = 0x3E;
    BITMANIP_Initialize(&tWriter, tPacket.aBuffer, sizeof(tPacket.aBuffer));
    SCMD_WriteVariableValue(&tWriter, !pItem ? -1 : pItem->dwUnitId);
    sub_00000001407CD3B0(&tWriter, 1, 1);
    sub_00000001407CD3B0(&tWriter, nStatId, 9);
    SCMD_WriteVariableValue(&tWriter, nValue);
    if (nStatLayer < 0x100)
    {
        sub_00000001407CD3B0(&tWriter, 0, 1);
        sub_00000001407CD3B0(&tWriter, nStatLayer, 8);
    }
    else
    {
        sub_00000001407CD3B0(&tWriter, 1, 1);
        sub_00000001407CD3B0(&tWriter, nStatLayer, 16);
    }
    const unsigned long long nSize = static_cast<unsigned long long>(BITMANIP_GetSize(&tWriter)) + 2;
    tPacket.nSize = static_cast<unsigned char>(nSize);
    D2GAME_PACKETS_SendPacket(pTarget, &tPacket, nSize);
}
