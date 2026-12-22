#include "D2Assert.h"

struct D2UnitStrc;
struct Context_14034FAA0;

// A 13-byte packet: its id, then three ints at 1, 5 and 9.
struct Packet_14034FAA0
{
    unsigned char aBytes[13];

    int Int(int nOffset) const { return *(const int*)(aBytes + nOffset); }
};

void* sub_00000001403C3C30(D2UnitStrc* pUnit, int nId);   // 0x00000001403C3C30
int sub_00000001403C0920(Context_14034FAA0* pContext, D2UnitStrc* pUnit, void* pItem, int nSecond, int nThird);   // 0x00000001403C0920

// Handles a 13-byte packet: looks the first value up on the unit and passes it on with the other two.
// 0x000000014034FAA0
int sub_000000014034FAA0(Context_14034FAA0* pContext, D2UnitStrc* pUnit, const Packet_14034FAA0* pPacket, int nSize)
{
    D2_ASSERT(nSize == sizeof(Packet_14034FAA0));
    Packet_14034FAA0 tPacket = *pPacket;
    int nResult = sub_00000001403C0920(pContext, pUnit, sub_00000001403C3C30(pUnit, tPacket.Int(1)), tPacket.Int(5), tPacket.Int(9));
    return nResult == 1 ? 1 : nResult;
}
