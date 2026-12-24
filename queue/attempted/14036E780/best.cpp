#include "D2Assert.h"

typedef unsigned char uint8_t;

struct StatRecord;
struct StatList_14036E780
{
    char pad00[0x1C];
    unsigned int dwFlags;                   // 0x1C
    char pad20[0x48];
    StatList_14036E780* pNext;              // 0x68
    char pad70[0x60];
    StatList_14036E780* pFirst;             // 0xD0
};
struct Unit
{
    int type;                               // 0x00
    unsigned classId;                       // 0x04
    unsigned id;                            // 0x08
    char pad0C[0x7C];
    StatList_14036E780* stats;              // 0x88
    char pad90[0x12d];
    unsigned char tableIndex;               // 0x1BD
};
struct StatList;
struct Record_1400DD5D0 { char data[0x144]; };
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char, int);         // 0x00000001400DD5D0
int GetTotal(StatList*, int, StatRecord*);                          // 0x000000014020BB70

struct D2DataTablesStrc
{
    char unk0x000[0x1268];
    int nMaxValue;                          // 0x1268
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0

inline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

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
    int nId;
};
void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0

#pragma pack(push, 1)
struct Packet_14036E780
{
    unsigned char nHeader;                  // 0x00
    unsigned char nUnitType;                // 0x01
    unsigned int dwUnitId;                  // 0x02
    unsigned short nValue;                  // 0x06
};
#pragma pack(pop)

// Sends packet 0x11 with stat 178 from the unit's first flagged stat list, when it is set and within the data
// tables' limit.
// 0x000000014036E780
void sub_000000014036E780(Unit* pUnit, Target_140313930* pClient)
{
    D2_ASSERT(pUnit);
    StatList_14036E780* pList = pUnit->stats;
    if (!pList || (int)pList->dwFlags >= 0)
        return;
    for (pList = pList->pFirst; pList; pList = pList->pNext)
    {
        if (pList->dwFlags & 0x80)
            break;
    }
    if (!pList)
        return;
    int nValue;
    auto record = sub_00000001400DD5D0(pUnit->tableIndex, 178);
    if (!record)
        nValue = 0;
    else
    {
        nValue = GetTotal(reinterpret_cast<StatList*>(pList), 178 << 16, reinterpret_cast<StatRecord*>(record));
        if (nValue < 0)
            return;
    }
    if (nValue > DATATBLS_GetDataTables(pUnit->tableIndex)->nMaxValue)
        return;
    Packet_14036E780 tPacket = { 0x11, (unsigned char)pUnit->type, pUnit->id, (unsigned short)nValue };
    if (!pClient)
        return;
    sub_00000001403147B0(pClient);
    StringRange_140313930 tRange = { reinterpret_cast<const char*>(&tPacket), reinterpret_cast<const char*>(&tPacket) + sizeof(tPacket) };
    reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pClient->nId, &tRange);
}
