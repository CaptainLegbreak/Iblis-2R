#include <emmintrin.h>

struct D2UnitStrc
{
    char _unk0x00[0x08];
    unsigned int dwUnitId;                  // 0x08
};

struct BitWriter_14075C470
{
    unsigned char* pCurrent;                // 0x00, the byte being filled
    unsigned long long nCapacityBits;       // 0x08
    long long nBytePos;                     // 0x10
    unsigned long long nBitPos;             // 0x18
    int bFull;                              // 0x20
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
    virtual void Send(int nTarget, StringRange_140313930* pData);
};

struct Target_140313930
{
    int nId;                                // 0x00
};

struct D2GSPacketSrv3E
{
    unsigned char nHeader;                  // 0x00
    unsigned char nSize;                    // 0x01
    unsigned char aBuffer[32];              // 0x02
};

extern const int g_0000000141578E90[];   // 0x0000000141578E90

// non-original: the parameter is a one-member struct, for its register (as in the verified 0x14075C470).
struct Writer_14075C470
{
    BitWriter_14075C470* pWriter;
};

// Writes the low nBits of nValue, least significant first; when they don't fit, it marks the buffer full and moves
// to its end instead.
// 0x000000014075C470
static __declspec(noinline) void sub_000000014075C470(Writer_14075C470 tWriter, int nValue, unsigned long long nBits)
{
    if (tWriter.pWriter->nBytePos * 8 + tWriter.pWriter->nBitPos + nBits > tWriter.pWriter->nCapacityBits)
    {
        tWriter.pWriter->nBytePos = static_cast<int>(tWriter.pWriter->nCapacityBits >> 3);
        tWriter.pWriter->nBitPos = 0;
        tWriter.pWriter->bFull = 1;
        return;
    }

    if (!tWriter.pWriter->nBitPos)
        *tWriter.pWriter->pCurrent = 0;

    while (nBits)
    {
        unsigned long long nFree = 8 - tWriter.pWriter->nBitPos;
        unsigned long long nCount = nFree <= nBits ? nFree : nBits;
        *tWriter.pWriter->pCurrent |= static_cast<unsigned char>((g_0000000141578E90[nCount] & nValue) << tWriter.pWriter->nBitPos);
        tWriter.pWriter->nBitPos += nCount;
        if (tWriter.pWriter->nBitPos != 8)
            return;
        ++tWriter.pWriter->nBytePos;
        unsigned char* pNext = tWriter.pWriter->pCurrent + 1;
        tWriter.pWriter->pCurrent = pNext;
        tWriter.pWriter->nBitPos = 0;
        if (static_cast<unsigned long long>(tWriter.pWriter->nBytePos * 8) < tWriter.pWriter->nCapacityBits)
            *pNext = 0;
        nValue >>= nCount;
        nBits -= nCount;
    }
}

// non-original: calls it with the plain pointer, so that no struct is made for the argument.
inline void BITMANIP_Write(BitWriter_14075C470* pWriter, int nValue, unsigned long long nBits)
{
    typedef void (*WriteFn)(BitWriter_14075C470* pWriter, int nValue, unsigned long long nBits);
    reinterpret_cast<WriteFn>(sub_000000014075C470)(pWriter, nValue, nBits);
}

extern char g_0000000141915830[];   // 0x0000000141915830
void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline void BITMANIP_Initialize(BitWriter_14075C470* pWriter, unsigned char* pBuffer, unsigned long long nSize)
{
    pWriter->pCurrent = pBuffer;
    // non-original: written as one, the way the original stores its two constants
    _mm_storeu_si128(reinterpret_cast<__m128i*>(&pWriter->nCapacityBits), _mm_set_epi64x(0, 8 * nSize));
    pWriter->nBitPos = 0;
    pWriter->bFull = 0;
}

inline unsigned long long BITMANIP_GetSize(const BitWriter_14075C470* pWriter)
{
    return pWriter->nBitPos ? pWriter->nBytePos + 1 : pWriter->nBytePos;
}

inline void SCMD_WriteVariableValue(BitWriter_14075C470* pWriter, unsigned int nValue)
{
    if (nValue < 0x100)
    {
        BITMANIP_Write(pWriter, 0, 1);
        BITMANIP_Write(pWriter, nValue, 8);
    }
    else
    {
        BITMANIP_Write(pWriter, 1, 1);
        if (nValue < 0x10000)
        {
            BITMANIP_Write(pWriter, 0, 1);
            BITMANIP_Write(pWriter, nValue, 16);
        }
        else
        {
            BITMANIP_Write(pWriter, 1, 1);
            BITMANIP_Write(pWriter, nValue, 32);
        }
    }
}

inline void D2GAME_PACKETS_SendPacket(Target_140313930* pTarget, const void* pPacket, unsigned long long nSize)
{
    if (pTarget)
    {
        sub_00000001403147B0(pTarget);
        StringRange_140313930 tRange = { static_cast<const char*>(pPacket), static_cast<const char*>(pPacket) + nSize };
        reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pTarget->nId, &tRange);
    }
}

// Sends one stat of an item to a client (packet 0x3E), each value in as few bits as it needs.
// After Iblis-Codex's D2GAME_PACKETS_SendPacket0x3E.
// 0x00000001403122E0
void D2GAME_PACKETS_SendPacket0x3E(Target_140313930* pTarget, D2UnitStrc* pItem, int nUnused, int nStatId, unsigned int nValue, unsigned short nStatLayer)
{
    BitWriter_14075C470 tWriter;
    D2GSPacketSrv3E tPacket = {};
    tPacket.nHeader = 0x3E;
    BITMANIP_Initialize(&tWriter, tPacket.aBuffer, sizeof(tPacket.aBuffer));
    SCMD_WriteVariableValue(&tWriter, !pItem ? -1 : pItem->dwUnitId);
    BITMANIP_Write(&tWriter, 1, 1);
    BITMANIP_Write(&tWriter, nStatId, 9);
    SCMD_WriteVariableValue(&tWriter, nValue);
    if (nStatLayer < 0x100)
    {
        BITMANIP_Write(&tWriter, 0, 1);
        BITMANIP_Write(&tWriter, nStatLayer, 8);
    }
    else
    {
        BITMANIP_Write(&tWriter, 1, 1);
        BITMANIP_Write(&tWriter, nStatLayer, 16);
    }
    const unsigned long long nSize = static_cast<unsigned long long>(BITMANIP_GetSize(&tWriter)) + 2;
    tPacket.nSize = static_cast<unsigned char>(nSize);
    D2GAME_PACKETS_SendPacket(pTarget, &tPacket, nSize);
}
