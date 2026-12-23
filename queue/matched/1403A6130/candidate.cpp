#include "D2Assert.h"

struct BitReader_1400FD2E0
{
    const void* pData;                      // 0x00
    long long nBitCount;                    // 0x08
    long long nBitPos;                      // 0x10
    long long nCache;                       // 0x18
    int nCacheBits;                         // 0x20
};

struct D2UnitStrc;

struct D2GameStrc
{
    char _unk0x00[0x106];
    unsigned char nDataSet;                 // 0x106
};

struct D2ItemStatCostTxt
{
    char _unk0x00[0x05];
    unsigned char nFlags;                 // 0x05
    char _unk0x06[0x0A - 0x06];
    unsigned char nCsvBits;                 // 0x0A
    unsigned char nCsvParam;                // 0x0B
    char _unk0x0C[0x144 - 0x0C];
};

struct D2DataTablesStrc
{
    char _unk0x00[0x1290];
    D2ItemStatCostTxt* pItemStatCostTxt;    // 0x1290
    unsigned long long nItemStatCostTxtRecordCount;   // 0x1298
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40
unsigned int sub_00000001407CD480(BitReader_1400FD2E0* pReader, unsigned long long nBits);   // 0x00000001407CD480
// iblis: differs the same object, seen through the types this unit names
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x0000000140254410

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline D2ItemStatCostTxt* SKILLS_GetItemStatCostTxtRecord(unsigned char nDataSet, int nStatId)
{
    D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nDataSet);
    if (nStatId >= 0 && static_cast<unsigned long long>(nStatId) < pDataTables->nItemStatCostTxtRecordCount)
    {
        return &pDataTables->pItemStatCostTxt[nStatId];
    }
    return nullptr;
}

inline void BITMANIP_Initialize(BitReader_1400FD2E0* pBuffer, const void* pBitStream, long long nSize)
{
    pBuffer->pData = pBitStream;
    pBuffer->nBitCount = 8 * nSize;
    pBuffer->nBitPos = 0;
    pBuffer->nCache = 0;
    pBuffer->nCacheBits = 0;
}

inline long long BITMANIP_GetSize(BitReader_1400FD2E0* pBuffer)
{
    return pBuffer->nCache ? pBuffer->nBitPos + 1 : pBuffer->nBitPos;
}

inline unsigned int BITMANIP_ReadSigned(BitReader_1400FD2E0* pBuffer, int nBits)
{
    unsigned int nValue = sub_00000001407CD480(pBuffer, nBits);
    if (nBits < sizeof(nValue) * 8 && (nValue & (1 << (static_cast<unsigned long long>(nBits) - 1))))
    {
        nValue |= 0xFFFFFFFF << static_cast<unsigned long long>(nBits);
    }
    return static_cast<unsigned int>(nValue);
}

// Reads a saved player's stats: a stat id of 9 bits, its layer and its value, up to the id 511.
// After Iblis-Codex's PLRSAVE2_ReadStatsEx.
// 0x00000001403A6130
int PLRSAVE2_ReadStatsEx(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned char** ppSection, unsigned char* pEnd)
{
    unsigned char* pData = *ppSection;
    if (&pData[2] > pEnd)
    {
        return 0x12;
    }

    const unsigned short nHeader = *reinterpret_cast<unsigned short*>(pData);
    pData += 2;
    if (nHeader != 0x6667)
    {
        return 0x12;
    }

    BitReader_1400FD2E0 tReader;
    BITMANIP_Initialize(&tReader, pData, pEnd - pData);

    for (int nStatId = sub_00000001407CD480(&tReader, 9); nStatId < 511; nStatId = sub_00000001407CD480(&tReader, 9))
    {
        unsigned long long nLayer = 0;
        D2ItemStatCostTxt* pItemStatCostTxtRecord = SKILLS_GetItemStatCostTxtRecord(pGame->nDataSet, nStatId);
        if (!pItemStatCostTxtRecord)
        {
            return 0x12;
        }
        const unsigned char nBits = pItemStatCostTxtRecord->nCsvBits;
        if (!nBits)
        {
            return 0x12;
        }

        const unsigned char nLayerBits = pItemStatCostTxtRecord->nCsvParam;
        if (nLayerBits)
        {
            nLayer = BITMANIP_ReadSigned(&tReader, nLayerBits);
        }

        int nValue;
        if (nBits < 32 && (pItemStatCostTxtRecord->nFlags & 0x10))
        {
            nValue = BITMANIP_ReadSigned(&tReader, nBits);
        }
        else
        {
            nValue = sub_00000001407CD480(&tReader, nBits);
        }

        STATLIST_SetUnitStat(pUnit, nStatId, nValue, static_cast<unsigned short>(nLayer));
    }

    *ppSection = &pData[BITMANIP_GetSize(&tReader)];
    return 0;
}
