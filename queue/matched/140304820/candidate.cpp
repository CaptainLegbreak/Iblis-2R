#include "D2Assert.h"
#include <string.h>
struct D2UnitStrc;
struct Context_140304820;

// A 13-byte packet: its id, then three ints.
#pragma pack(push, 1)
struct Packet_140304820
{
    unsigned char nId;                      // 0x00
    int nFirst;                             // 0x01
    int nSecond;                            // 0x05
    int nThird;                             // 0x09
};
#pragma pack(pop)

D2UnitStrc* sub_0000000140377F60(D2UnitStrc* pUnit, int nUnitId);   // 0x0000000140377F60
int sub_0000000140374C40(Context_140304820* pContext, D2UnitStrc* pUnit, void* pItem, int nSecond, int nThird);   // 0x0000000140374C40

// Handles a 13-byte packet: looks the first value up on the unit and passes it on with the other two.
// 0x0000000140304820
int sub_0000000140304820(Context_140304820* pContext, D2UnitStrc* pUnit, const void* pPacket, int nSize)
{
    D2_ASSERT(nSize == sizeof(Packet_140304820));
    Packet_140304820 tPacket;
    memcpy(&tPacket, pPacket, nSize);
    int nResult = sub_0000000140374C40(pContext, pUnit, ((void*)sub_0000000140377F60((D2UnitStrc*)((void*)pUnit), tPacket.nFirst)), tPacket.nSecond, tPacket.nThird);
    return nResult == 1 ? 1 : nResult;
}
