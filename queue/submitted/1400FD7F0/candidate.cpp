struct Unit;
Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30

struct sub_0000000140077B70_Object;
void sub_00000001400CA530(sub_0000000140077B70_Object* pObject, int nFirst, int nSecond, int nThird, int nFourth, int nFifth);   // 0x00000001400CA530
void sub_00000001401CF330(Unit* pUnit, int nFirst, int nSecond, Unit* pTarget, int nThird, int nFourth, unsigned short nFifth);   // 0x00000001401CF330

// The unit's type, at its start.
struct UnitType_1400FD7F0
{
    unsigned int nType;                 // 0x00
};

#pragma pack(push, 1)
// A packet naming two units and the values to apply between them.
struct Packet_1400FD7F0
{
    unsigned char nCommand;             // 0x00
    unsigned char nUnitType;            // 0x01
    int nUnitId;                        // 0x02
    unsigned short n06;                 // 0x06
    unsigned char n08;                  // 0x08
    unsigned char nTargetType;          // 0x09
    int nTargetId;                      // 0x0A
    unsigned short n0E;                 // 0x0E
    unsigned short n10;                 // 0x10
    unsigned short n12;                 // 0x12
};
#pragma pack(pop)

// 0x00000001400FD7F0
void sub_00000001400FD7F0(const Packet_1400FD7F0* pPacket)
{
    Unit* pUnit = sub_000000014006DD30(pPacket->nUnitId, pPacket->nUnitType);
    if (!pUnit)
        return;
    if (reinterpret_cast<UnitType_1400FD7F0*>(pUnit)->nType <= 1)
        sub_00000001400CA530(reinterpret_cast<sub_0000000140077B70_Object*>(pUnit), pPacket->n0E, pPacket->n10, 0, 0, 0);
    Unit* pTarget = sub_000000014006DD30(pPacket->nTargetId, pPacket->nTargetType);
    if (pTarget)
        sub_00000001401CF330(pUnit, pPacket->n06, pPacket->n08, pTarget, 0, 0, pPacket->n12);
}
