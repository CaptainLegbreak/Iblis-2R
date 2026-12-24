#include "D2Assert.h"
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma function(memcpy)
#pragma intrinsic(memset)

struct sub_000000014006DF60_Object;

void sub_00000001400B2F80(sub_000000014006DF60_Object* pObject, int nFirst, int nSecond, int nThird, int nFourth, int nFifth);   // 0x00000001400B2F80
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x124 - 0x04];
    unsigned int dwFlagEx;                  // 0x124
};

struct EventArgs_1400B5960
{
    int nEnable;        // 0x00
    int nUnused04;      // 0x04
    int nValue;         // 0x08
};

int sub_00000001400D8320(int nEvent, D2UnitStrc* pUnit, void* pArg, int nValue);   // 0x00000001400D8320
// iblis: differs this unit tail-calls it and returns its result, so it must return int here
void sub_00000001400BA4F0(int nEvent, D2UnitStrc* pUnit, void* pArg, int nValue);   // 0x00000001400BA4F0
void sub_00000001400CF410(int nEvent, D2UnitStrc* pUnit, void* pArg, int nValue);   // 0x00000001400CF410
int sub_000000014006C1A0(D2UnitStrc* pUnit, int nUnused);   // 0x000000014006C1A0

// Hands a unit event to the handler for the unit's type; for type 4 event 2 also sets or clears extended flag 2.
// 0x00000001400B5960
static __declspec(noinline) int sub_00000001400B5960(int nEvent, D2UnitStrc* pUnit, EventArgs_1400B5960* pArgs, int nValue, int nAltValue)
{
    D2_ASSERT(pUnit);

    switch (pUnit->dwUnitType)
    {
    case 0:
        return sub_00000001400D8320(nEvent, pUnit, pArgs, nValue);
    case 1:
        sub_00000001400BA4F0(nEvent, pUnit, pArgs, nAltValue);
        break;
    case 2:
        sub_00000001400CF410(nEvent, pUnit, pArgs, nValue);
        return 1;
    case 4:
    {
        int nEnable = pArgs->nEnable;
        if (nEvent == 2)
        {
            sub_000000014006C1A0(pUnit, pArgs->nValue);
            if (nEnable)
                pUnit->dwFlagEx |= 2;
            else
                pUnit->dwFlagEx &= ~2u;
        }
        return 1;
    }
    }
    return 1;
}

#pragma pack(push, 1)
struct Packet_1400DF030
{
    unsigned char aUnk00[5];
    unsigned char nEvent;                   // 0x05
    unsigned short nX;                      // 0x06
    unsigned short nY;                      // 0x08
    unsigned char n0A;                      // 0x0A
    int n0B;                                // 0x0B
    unsigned char n0F;                      // 0x0F
    unsigned char n10;                      // 0x10
    unsigned char n11;                      // 0x11
    short n12;                              // 0x12
    unsigned char n14;                      // 0x14
    unsigned char nCount;                   // 0x15
    unsigned char n16;                      // 0x16
    unsigned int aValues[15];               // 0x17
};
#pragma pack(pop)

struct Args_1400DF030
{
    int n00;                                // 0x00
    int n04;
    int n08;                                // 0x08
    int n0C;
    unsigned long long n10;                 // 0x10
    int n18;                                // 0x18
    int n1C;
    int n20;                                // 0x20
    int n24;
    int n28;                                // 0x28
    int n2C;
    int n30;                                // 0x30
    int n34;
    unsigned char nCount;                   // 0x38
    unsigned char n39;                      // 0x39
    short n3A;
    int nX;                                 // 0x3C
    int nY;                                 // 0x40
    unsigned int aValues[15];               // 0x44
};

// Unpacks a unit event from the server, moves the unit and hands it the event.
// 0x00000001400DF030
void sub_00000001400DF030(D2UnitStrc* pUnit, const Packet_1400DF030* pPacket)
{
    int nValue = pPacket->n0B;
    D2_ASSERT(pUnit);
    Args_1400DF030 tArgs;
    tArgs.n04 = 0;
    tArgs.n0C = 0;
    tArgs.n1C = 0;
    tArgs.n24 = 0;
    tArgs.n2C = 0;
    tArgs.n34 = 0;
    tArgs.n3A = 0;
    memset(tArgs.aValues, 0, sizeof(tArgs.aValues));
    tArgs.n00 = pPacket->n0A;
    tArgs.n08 = nValue;
    tArgs.n10 = pPacket->n0F;
    tArgs.n18 = pPacket->n11;
    tArgs.n20 = pPacket->n12;
    tArgs.n28 = pPacket->n14;
    tArgs.n30 = pPacket->n10;
    unsigned char nCount = pPacket->nCount;
    tArgs.nCount = nCount;
    tArgs.n39 = pPacket->n16;
    tArgs.nX = pPacket->nX;
    tArgs.nY = pPacket->nY;
    memcpy(tArgs.aValues, pPacket->aValues, nCount * sizeof(unsigned int));
    sub_00000001400B2F80((sub_000000014006DF60_Object*)pUnit, pPacket->nX, pPacket->nY, 0, 0, 0);
    sub_00000001400B5960(pPacket->nEvent, pUnit, (EventArgs_1400B5960*)&tArgs, 1, 1);
}
