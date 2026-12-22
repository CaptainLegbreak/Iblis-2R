struct D2UnitStrc
{
    unsigned int dwUnitType;                // 0x00
};
struct sub_0000000140077B70_Object;
void sub_00000001400CA530(sub_0000000140077B70_Object* pObject, int nFirst, int nSecond, int nThird, int nFourth, int nFifth);   // 0x00000001400CA530
int sub_00000001400EFC40(int nEvent, D2UnitStrc* pUnit, void* pArg, int nValue);   // 0x00000001400EFC40
// iblis: differs its definition is typed by another unit; the event, the unit and the arguments as in 0x1400CCE90
void sub_00000001400D1BF0(int nEvent, D2UnitStrc* pUnit, void* pArg, int nValue);   // 0x00000001400D1BF0
void sub_00000001400E6AC0(int nEvent, D2UnitStrc* pUnit, void* pArg);   // 0x00000001400E6AC0
// iblis: differs this caller sets three arguments; 0x1400CCE90 lets its own fourth pass through

#pragma pack(push, 1)
struct Packet_1400FD910
{
    unsigned char aUnknown00[6];            // 0x00
    unsigned short nSkill;                  // 0x06
    unsigned char nMode;                    // 0x08
    unsigned char nLevel;                   // 0x09
    int nTarget;                            // 0x0A
    unsigned short nX;                      // 0x0E
    unsigned short nY;                      // 0x10
};
#pragma pack(pop)
struct Arguments_1400FD910
{
    int nSkill;                             // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
    int n0C;                                // 0x0C
    int nLevel;                             // 0x10
    int n14;                                // 0x14
    int nTarget;                            // 0x18
    int n1C;                                // 0x1C
    int nMode;                              // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    unsigned long long n30;                 // 0x30
};

// Moves the unit to the packet's position, then starts the packet's skill through the handler for the unit's type.
// 0x00000001400FD910
void sub_00000001400FD910(D2UnitStrc* pUnit, const Packet_1400FD910* pPacket)
{ D2UnitStrc*& l_pUnit = pUnit;
    if (!l_pUnit)
        return;
    const int nSkill = pPacket->nSkill;
    const int nTarget = pPacket->nTarget;
    if (l_pUnit->dwUnitType == 0 || l_pUnit->dwUnitType == 1)
        sub_00000001400CA530(reinterpret_cast<sub_0000000140077B70_Object*>(l_pUnit), pPacket->nX, pPacket->nY, 0, 0, 0);
    Arguments_1400FD910 tArguments = {};
    tArguments.nSkill = nSkill;
    tArguments.n08 = -1;
    tArguments.nLevel = pPacket->nLevel;
    tArguments.nTarget = nTarget;
    tArguments.nMode = pPacket->nMode;
    switch (l_pUnit->dwUnitType)
    {
    case 0:
        sub_00000001400EFC40(22, l_pUnit, &tArguments, 1);
        break;
    case 1:
        sub_00000001400D1BF0(22, l_pUnit, &tArguments, 0);
        break;
    case 2:
        sub_00000001400E6AC0(22, l_pUnit, &tArguments);
        break;
    }
}
