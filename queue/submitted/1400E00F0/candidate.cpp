#include "D2Assert.h"

struct Unit;
struct sub_000000014006DF60_Object;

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
void sub_00000001400B2F80(sub_000000014006DF60_Object* pObject, unsigned short nFirst, unsigned short nSecond, int nThird, int nFourth, int nFifth);   // 0x00000001400B2F80
// iblis: differs this caller passes the two values as 16-bit fields, zero-extended at the call

#pragma pack(push, 1)
// One entry: the unit's type and id and two values to apply.
struct Entry_1400E00F0
{
    unsigned char nUnitType;                // 0x00
    unsigned int nUnitId;                   // 0x01
    unsigned short nFirst;                  // 0x05
    unsigned short nSecond;                 // 0x07
};

// A packet listing several units.
struct Packet_1400E00F0
{
    unsigned char aHeader[3];               // 0x00
    unsigned char nCount;                   // 0x03
    Entry_1400E00F0 aEntries[1];            // 0x04
};
#pragma pack(pop)

// Applies each entry's two values to the unit it names (entries whose unit is not found are skipped).
// 0x00000001400E00F0
void sub_00000001400E00F0(Packet_1400E00F0* pPacket)
{
    D2_ASSERT(pPacket->nCount);
    Entry_1400E00F0* pEntry = pPacket->aEntries;
    for (int i = 0; i < pPacket->nCount; pEntry++, i++)
    {
        unsigned short nFirst = pEntry->nFirst;
        unsigned short nSecond = pEntry->nSecond;
        Unit* pUnit = CLIENT_FindUnit(pEntry->nUnitId, pEntry->nUnitType);
        if (pUnit)
            sub_00000001400B2F80((sub_000000014006DF60_Object*)pUnit, nFirst, nSecond, 0, 0, 0);
    }
}
