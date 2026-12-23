#include "D2Assert.h"
#include <string.h>
struct D2UnitStrc;
struct Context_14034FAA0;

// A 13-byte packet: its id, then three ints.
#pragma pack(push, 1)
struct Packet_14034FAA0
{
    unsigned char nId;                      // 0x00
    int nFirst;                             // 0x01
    int nSecond;                            // 0x05
    int nThird;                             // 0x09
};
#pragma pack(pop)

D2UnitStrc* sub_00000001403C3C30(D2UnitStrc* pUnit, int nUnitId);   // 0x00000001403C3C30
int sub_00000001403C0920(Context_14034FAA0* pContext, D2UnitStrc* pUnit, void* pItem, int nSecond, int nThird);   // 0x00000001403C0920

// Handles a 13-byte packet: looks the first value up on the unit and passes it on with the other two.
// 0x000000014034FAA0
int sub_000000014034FAA0(Context_14034FAA0* pContext, D2UnitStrc* pUnit, const void* pPacket, int nSize)
{
    D2_ASSERT(nSize == sizeof(Packet_14034FAA0));
    Packet_14034FAA0 tPacket;
    memcpy(&tPacket, pPacket, nSize);
    int nResult = sub_00000001403C0920(pContext, pUnit, ((void*)sub_00000001403C3C30((D2UnitStrc*)((void*)pUnit), tPacket.nFirst)), tPacket.nSecond, tPacket.nThird);
    return nResult == 1 ? 1 : nResult;
}
