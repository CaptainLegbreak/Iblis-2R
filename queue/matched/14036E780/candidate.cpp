// Sends the client the unit's stat 0xB2 from its first stat list flagged 0x80 (packet 0x11: unit type, unit id and
// the 16-bit value), when the value is not negative and within the count at 0x1268 of the unit's data tables.
#include "D2Assert.h"
#include <emmintrin.h>

struct StatList
{
    char p0[0x1C];
    int flags;                              // 0x1C
    char p20[0x68 - 0x20];
    StatList* previous;                     // 0x68
};
struct StatsEx
{
    char p0[0x1C];
    int flags;                              // 0x1C
    char p20[0x90 - 0x20];
    StatList* last;                         // 0xD0
};
struct Unit
{
    int type;                               // 0x000
    int classId;                            // 0x004
    unsigned int id;                        // 0x008
    char pC[0x88 - 0xC];
    StatsEx* stats;                         // 0x088
    char p90[0x1BD - 0x90];
    unsigned char tableIndex;               // 0x1BD
};
struct D2DataTablesStrc
{
    char p0[0x1230];
    int nRecords_1268;                      // 0x1268
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused;
};
extern D2DataTablesSlotStrc g_aDataTables[4];       // 0x141D259C0

struct StatRecord;
struct Record_1400DD5D0;
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
int sub_000000014020BB70(StatList* pList, int nLayerStat, StatRecord* pRecord);   // 0x000000014020BB70

struct StringRange_140313930
{
    const char* pBegin;
    const char* pEnd;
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

struct Target_140313930
{
    int nId;                                // 0x00
};
void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0

#pragma pack(push, 1)
struct Packet0x11
{
    unsigned char nHeader;                  // 0x00
    unsigned char nUnitType;                // 0x01
    unsigned int nUnitId;                   // 0x02
    unsigned short nValue;                  // 0x06
};
#pragma pack(pop)

// non-original: keeps the type in a full register, through a vector register that leaves no code.
__forceinline int Keep(int nValue)
{
    return _mm_cvtsi128_si32(_mm_cvtsi32_si128(nValue));
}

inline unsigned int UNITS_GetUnitId(Unit* pUnit)
{
    if (!pUnit)
        return -1;
    return pUnit->id;
}

inline const D2DataTablesStrc* Tables(unsigned char tableIndex)
{
    D2_ASSERT(tableIndex >= 1 && tableIndex <= 3);
    return g_aDataTables[tableIndex].pDataTables;
}

inline int GetStat(Unit* pUnit, StatList* pList, int nStat)
{
    Record_1400DD5D0* pRecord = sub_00000001400DD5D0(pUnit->tableIndex, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pList, nStat << 16, reinterpret_cast<StatRecord*>(pRecord));
}

inline StatList* FindStatListByFlag(StatsEx* stats, int nFlag)
{
    if (stats && stats->flags < 0)
    {
        for (StatList* list = stats->last; list; list = list->previous)
        {
            if (list->flags & nFlag)
                return list;
        }
    }
    return nullptr;
}

// 0x000000014036E780
void sub_000000014036E780(Unit* pUnit, Target_140313930* pClient)
{
    D2_ASSERT(pUnit);
    StatList* pList = FindStatListByFlag(pUnit->stats, 0x80);
    if (!pList)
        return;

    const int nValue = GetStat(pUnit, pList, 0xB2);
    if (nValue < 0)
        return;
    if (nValue > Tables(pUnit->tableIndex)->nRecords_1268)
        return;

    Packet0x11 tPacket;
    tPacket.nHeader = 0x11;
    // The null-checked id getter loads the id before the type, as the image does.
    const unsigned int nUnitId = UNITS_GetUnitId(pUnit);
    tPacket.nUnitType = static_cast<unsigned char>(Keep(pUnit->type));
    tPacket.nUnitId = nUnitId;
    tPacket.nValue = static_cast<unsigned short>(nValue);
    if (!pClient)
        return;
    sub_00000001403147B0(pClient);
    StringRange_140313930 tRange = { reinterpret_cast<const char*>(&tPacket), reinterpret_cast<const char*>(&tPacket + 1) };
    reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pClient->nId, &tRange);
}
