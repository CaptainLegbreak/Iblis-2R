 
#include "D2Assert.h"

struct BitWriter_14075C470
{
    unsigned char* pCurrent;                // 0x00, the byte being filled
    unsigned long long nCapacityBits;       // 0x08
    long long nBytePos;                     // 0x10
    unsigned long long nBitPos;             // 0x18
    int bFull;                              // 0x20
};
extern const int g_0000000141578E90[];   // 0x0000000141578E90

struct Writer_14075C470
{
    BitWriter_14075C470* pWriter;
    Writer_14075C470(BitWriter_14075C470* pWriterIn) : pWriter(pWriterIn) {}
};
__declspec(noalias) void BITMANIP_Write(BitWriter_14075C470* pWriter, int nValue, unsigned long long nBits);   // 0x000000014075C470

struct D2StatStrc
{
    int nLayerStat;                         // 0x00
    int nValue;                             // 0x04
};
struct D2StatListStrc
{
    char unk0x00[0x30];
    D2StatStrc* pStat;                      // 0x30
    unsigned long long nStats;              // 0x38
};
struct D2UnitStrc
{
    char unk0x00[0x88];
    D2StatListStrc* stats;                  // 0x88
};
struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nItemFormat;              // 0x106
};
struct StatRecord
{
    char unk0x00[4];
    unsigned int dwFlags;                   // 0x04
    char unk0x08[2];
    unsigned char nSaveBits;                // 0x0A
    unsigned char nSaveParamBits;           // 0x0B
};
__declspec(noalias) StatRecord* STATLIST_FindStat(unsigned char nVersion, int nId);   // 0x00000001400DD5D0

inline void BITMANIP_Initialize(BitWriter_14075C470* pWriter, unsigned char* pBuffer, unsigned long long nSize)
{
    pWriter->pCurrent = pBuffer;
    pWriter->nCapacityBits = nSize * 8;
    pWriter->nBytePos = 0;
    pWriter->nBitPos = 0;
    pWriter->bFull = 0;
}

// The same as BITMANIP_Write, in place.
__forceinline void BITMANIP_WriteInline(BitWriter_14075C470* pWriter, int nValue, unsigned long long nBits)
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

    for (; nBits;)
    {
        unsigned long long nFree = 8 - pWriter->nBitPos;
        unsigned long long nCount = nFree <= nBits ? nFree : nBits;
        *pWriter->pCurrent |= static_cast<unsigned char>((g_0000000141578E90[nCount] & nValue) << pWriter->nBitPos);
        pWriter->nBitPos += nCount;
        if (pWriter->nBitPos != 8)
            return;
        ++pWriter->pCurrent;
        pWriter->nBitPos = 0;
        ++pWriter->nBytePos;
        if (static_cast<unsigned long long>(pWriter->nBytePos * 8) < pWriter->nCapacityBits)
            *pWriter->pCurrent = 0;
        nValue >>= nCount;
        nBits -= nCount;
    }
}

inline unsigned long long BITMANIP_GetSize(const BitWriter_14075C470* pWriter)
{
    unsigned long long nSize = pWriter->nBytePos;
    if (pWriter->nBitPos)
        ++nSize;
    return nSize;
}

inline D2StatListStrc* STATLIST_GetStatListFromUnit(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    return pUnit->stats;
}

inline int STATLIST_CopyStats(D2StatListStrc* pStatList, D2StatStrc* pStats, unsigned long long nMax)
{
    if (!pStatList)
        return 0;
    const unsigned long long nStats = pStatList->nStats < nMax ? pStatList->nStats : nMax;
    D2StatStrc* pStat = pStatList->pStat;
    D2StatStrc* const pEnd = pStat + nStats;
    for (; pStat != pEnd; ++pStat)
    {
        pStats->nLayerStat = pStat->nLayerStat;
        pStats->nValue = pStat->nValue;
        ++pStats;
    }
    return (int)nStats;
}

// Writes the player's own stats into a save, packed to the bits each takes, after the section's mark; 1 when the mark
// doesn't fit.
// 0x0000000140355A30
int sub_0000000140355A30(D2GameStrc* pGame, D2UnitStrc* pPlayer, unsigned char** ppData, unsigned char* pEnd)
{
    unsigned char* pData = *ppData;
    if (pData + 2 > pEnd)
        return 1;
    *(unsigned short*)pData = 0x6667;
    pData += 2;
    BitWriter_14075C470 tWriter;
    BITMANIP_Initialize(&tWriter, pData, pEnd - pData);
    D2StatListStrc* pStatList = STATLIST_GetStatListFromUnit(pPlayer);
    if (pStatList)
    {
        alignas(8) char aRaw[0x1000]; D2StatStrc (&aStats)[0x200] = reinterpret_cast<D2StatStrc (&)[0x200]>(aRaw);
        const int nStats = STATLIST_CopyStats(pStatList, aStats, 0x200);
        for (int i = 0; i < nStats; ++i)
        {
            const int nStat = (unsigned short)(aStats[i].nLayerStat >> 16);
            const unsigned short nLayer = (unsigned short)aStats[i].nLayerStat;
            const int nValue = aStats[i].nValue;
            StatRecord* pRecord = STATLIST_FindStat(pGame->nItemFormat, nStat);
            if (!pRecord || pRecord->nSaveBits <= 0)
                continue;
            BITMANIP_WriteInline(&tWriter, nStat, 9);
            if (pRecord->nSaveParamBits)
                BITMANIP_Write(&tWriter, nLayer, pRecord->nSaveParamBits);
            BITMANIP_WriteInline(&tWriter, nValue, 32);
        }
    }
    BITMANIP_WriteInline(&tWriter, 0x1FF, 9);
    *ppData = pData + BITMANIP_GetSize(&tWriter);
    return 0;
}
