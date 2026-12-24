#include "D2Assert.h"

struct Unit;
struct sub_000000014006DF60_Object;

Unit* sub_0000000140067470(int nUnitId, int nUnitType);   // 0x0000000140067470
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
        Unit* pUnit = sub_0000000140067470(pEntry->nUnitId, pEntry->nUnitType);
        if (pUnit)
            sub_00000001400B2F80((sub_000000014006DF60_Object*)pUnit, nFirst, nSecond, 0, 0, 0);
    }
}
