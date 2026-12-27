// SCMD_UnitStateAllEx
// Replaces the states of a unit the client knows by those of a bit stream: state ids of 9 bits up to the id 511, each
// with a flag whether stats follow it, a stat id of 9 bits, its layer and its value, up to the id 511 again.
#include "D2Assert.h"

struct BitReader_1400E1060
{
    const void* pData;                      // 0x00
    long long nBitCount;                    // 0x08
    long long nBitPos;                      // 0x10
    long long nCache;                       // 0x18
    int nCacheBits;                         // 0x20
};

struct Unit
{
    int nType;                              // 0x000
    char _unk0x004[0x1BD - 0x004];
    unsigned char nVersion;                 // 0x1BD
};

struct D2ItemStatCostTxt
{
    char _unk0x00[0x04];
    unsigned char nSendFlags;               // 0x04
    char _unk0x05[0x08 - 0x05];
    unsigned char nSendBits;                // 0x08
    unsigned char nSendParam;               // 0x09
    char _unk0x0A[0x144 - 0x0A];
};

struct D2DataTablesStrc
{
    char _unk0x00[0x1258];
    D2ItemStatCostTxt* pItemStatCostTxt;    // 0x1258
    unsigned long long nItemStatCostTxtRecordCount;   // 0x1260
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused08;                        // 0x08
};

#pragma pack(push, 1)
struct Packet_1400E66B0
{
    unsigned char nHeader;                  // 0x00
    unsigned char nUnitType;                // 0x01
    int nUnitId;                            // 0x02
    unsigned char nSize;                    // 0x06
    unsigned char aData[1];                 // 0x07
};
#pragma pack(pop)

struct StatList;
struct Unit_14018C9A0;
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF
unsigned int sub_000000014075C540(BitReader_1400E1060* pReader, unsigned long long nBits);   // 0x000000014075C540
// iblis: differs the same object, seen through the types this unit names
// the client's units: one hash table of 128 lists for each unit type
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
Unit* sub_000000014006B290(unsigned int nPlace);   // 0x000000014006B290
// iblis: differs the parameters the caller really passes, and types of this unit
void sub_000000014018C4C0(Unit* pUnit, int nState);   // 0x000000014018C4C0
StatList* sub_000000014018C9A0(Unit_14018C9A0* pUnit, StatList* pList, int nState, int nStat, int nValue, unsigned short nLayer);   // 0x000000014018C9A0
void sub_000000014018CB40(Unit* pUnit, int nState);   // 0x000000014018CB40

inline unsigned char UNITS_GetVersion(Unit* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->nVersion;
}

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

inline void BITMANIP_Initialize(BitReader_1400E1060* pBuffer, const void* pBitStream, long long nSize)
{
    pBuffer->pData = pBitStream;
    pBuffer->nBitCount = 8 * nSize;
    pBuffer->nBitPos = 0;
    pBuffer->nCache = 0;
    pBuffer->nCacheBits = 0;
}

inline unsigned int BITMANIP_ReadSigned(BitReader_1400E1060* pBuffer, unsigned long long nBits)
{
    unsigned int nValue = sub_000000014075C540(pBuffer, nBits);
    if (nBits < sizeof(nValue) * 8 && (nValue & (1 << (nBits - 1))))
    {
        nValue |= 0xFFFFFFFF << nBits;
    }
    return nValue;
}

// 0x00000001400E66B0
void SCMD_UnitStateAllEx(Packet_1400E66B0* pPacket)
{
    Unit* pUnit = CLIENT_FindUnit(pPacket->nUnitId, pPacket->nUnitType);
    if (!pUnit)
        return;

    BitReader_1400E1060 tReader;
    BITMANIP_Initialize(&tReader, pPacket->aData, (unsigned long long)pPacket->nSize - 7);

    const unsigned char nVersion = sub_000000014006B290(g_PlayerIndex) ? UNITS_GetVersion(sub_000000014006B290(g_PlayerIndex)) : g_0000000141C78ABF;
    int nState = sub_000000014075C540(&tReader, 9);
    while (nState < 511)
    {
        sub_000000014018C4C0(pUnit, nState);
        if (sub_000000014075C540(&tReader, 1))
        {
            StatList* pList = nullptr;
            int nStatId = sub_000000014075C540(&tReader, 9);
            while (nStatId < 511)
            {
                D2ItemStatCostTxt* pItemStatCostTxtRecord = SKILLS_GetItemStatCostTxtRecord(nVersion, nStatId);
                if (!pItemStatCostTxtRecord)
                    return;
                const unsigned char nBits = pItemStatCostTxtRecord->nSendBits;
                if (!nBits)
                    return;

                unsigned short nLayer = 0;
                if (pItemStatCostTxtRecord->nSendParam > 0)
                    nLayer = BITMANIP_ReadSigned(&tReader, pItemStatCostTxtRecord->nSendParam);

                int nValue;
                if (nBits < 32 && (pItemStatCostTxtRecord->nSendFlags & 2))
                    nValue = BITMANIP_ReadSigned(&tReader, nBits);
                else
                    nValue = sub_000000014075C540(&tReader, nBits);

                pList = sub_000000014018C9A0(reinterpret_cast<Unit_14018C9A0*>(pUnit), pList, nState, nStatId, nValue, nLayer);
                nStatId = sub_000000014075C540(&tReader, 9);
            }
        }
        sub_000000014018CB40(pUnit, nState);
        nState = sub_000000014075C540(&tReader, 9);
    }
}
