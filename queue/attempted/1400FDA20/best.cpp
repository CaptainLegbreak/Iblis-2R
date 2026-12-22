// Handles a unit event packet: for players and monsters first applies the packet's two values (0x1400CA530), then
// raises event 21 with the packet's id, values and flag through the handler for the unit's type.
#pragma pack(push, 1)
struct Packet_1400FDA20
{
    char pad00[6];
    unsigned int dwId;                      // 0x06
    unsigned char nFlag;                    // 0x0A
    unsigned short wFirst;                  // 0x0B
    unsigned short wSecond;                 // 0x0D
    unsigned short wThird;                  // 0x0F
    unsigned short wFourth;                 // 0x11
};
#pragma pack(pop)

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
};

struct Zero16_1400FDA20
{
    int a[4];
};

struct EventArgs_1400FDA20
{
    unsigned long long nId;                 // 0x00
    int nIndex;                             // 0x08
    int n0C;                                // 0x0C
    int nFirst;                             // 0x10
    int n14;                                // 0x14
    int nSecond;                            // 0x18
    int n1C;                                // 0x1C
    int nFlag;                              // 0x20
    Zero16_1400FDA20 t24;                   // 0x24
    int n34;                                // 0x34
};

void sub_00000001400CA530(void* pObject, int nFirst, int nSecond, int nThird, int nFourth, int nFifth);   // 0x00000001400CA530
int sub_00000001400EFC40(int nEvent, D2UnitStrc* pUnit, void* pArg, int nValue);   // 0x00000001400EFC40
void sub_00000001400D1BF0(int nEvent, D2UnitStrc* pUnit, void* pArg, int nValue);   // 0x00000001400D1BF0
void sub_00000001400E6AC0(int nEvent, D2UnitStrc* pUnit, void* pArg);   // 0x00000001400E6AC0
// iblis: differs LTCG dropped the unused fourth argument at this call: the original sets no r9 here

// 0x00000001400FDA20
void sub_00000001400FDA20(D2UnitStrc* pUnit, Packet_1400FDA20* pPacket)
{
    if (!pUnit)
        return;
    unsigned int dwId = pPacket->dwId;
    int nFirst = pPacket->wFirst;
    int nSecond = pPacket->wSecond;
    if (pUnit->dwUnitType == 0 || pUnit->dwUnitType == 1)
        sub_00000001400CA530(pUnit, pPacket->wThird, pPacket->wFourth, 0, 0, 0);
    EventArgs_1400FDA20 tArgs;
    tArgs.nId = dwId;
    tArgs.nIndex = -1;
    tArgs.n0C = 0;
    tArgs.nFirst = nFirst;
    tArgs.n14 = 0;
    tArgs.nSecond = nSecond;
    tArgs.n1C = 0;
    tArgs.nFlag = pPacket->nFlag;
    tArgs.t24 = {};
    tArgs.n34 = 0;
    switch (pUnit->dwUnitType)
    {
    case 0:
        sub_00000001400EFC40(21, pUnit, &tArgs, 1);
        break;
    case 1:
        sub_00000001400D1BF0(21, pUnit, &tArgs, 0);
        break;
    case 2:
        sub_00000001400E6AC0(21, pUnit, &tArgs);
        break;
    }
}
