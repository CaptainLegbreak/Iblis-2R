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

extern const int g_000000014165AC38[];   // 0x000000014165AC38
extern char g_0000000141A04A30[];   // 0x0000000141A04A30
void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex and 0x1407CD3B0).
inline void BITMANIP_Initialize(BitWriter_1407CD3B0* pWriter, unsigned char* pBuffer, unsigned long long nSize)
{
    pWriter->pCurrent = pBuffer;
    pWriter->nCapacityBits = 8 * nSize;
    pWriter->nBytePos = 0;
    pWriter->nBitPos = 0;
    pWriter->bFull = 0;
}

inline void BITMANIP_Write(BitWriter_1407CD3B0* pWriter, int nValue, unsigned long long nBits)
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

inline void BITMANIP_WriteFirst(BitWriter_1407CD3B0* pWriter, int nValue, unsigned long long nBits)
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
        unsigned long long nCount;
        if (nFree <= nBits)
            nCount = nFree;
        else
            nCount = nBits;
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

inline unsigned long long BITMANIP_GetSize(const BitWriter_1407CD3B0* pWriter)
{
    return pWriter->nBitPos ? pWriter->nBytePos + 1 : pWriter->nBytePos;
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

// Sends a player's life, mana and stamina, position and target offset (packet 0x95).
// After Iblis-Codex's SCMD_SendVitals; this build adds a 32-bit field at the end.
// 0x000000014035B650
void SCMD_SendVitals(Target_14035EB80* pClient, unsigned short nHitpoints, unsigned short nMana, unsigned short nStamina, unsigned short nPosX, unsigned short nPosY, unsigned char nTargetOffsetX, unsigned char nTargetOffsetY, int nValue)
{
    unsigned char packet[17];
    BitWriter_1407CD3B0 bitBuffer;

    BITMANIP_Initialize(&bitBuffer, packet, sizeof(packet));
    BITMANIP_WriteFirst(&bitBuffer, 0x95, 8);
    BITMANIP_Write(&bitBuffer, nHitpoints, 15);
    BITMANIP_Write(&bitBuffer, nMana, 15);
    BITMANIP_Write(&bitBuffer, nStamina, 15);
    BITMANIP_Write(&bitBuffer, nPosX, 16);
    BITMANIP_Write(&bitBuffer, nPosY, 16);
    BITMANIP_Write(&bitBuffer, nTargetOffsetX, 8);
    BITMANIP_Write(&bitBuffer, nTargetOffsetY, 8);
    BITMANIP_Write(&bitBuffer, nValue, 32);

    D2GAME_PACKETS_SendPacket(pClient, packet, BITMANIP_GetSize(&bitBuffer));
}
