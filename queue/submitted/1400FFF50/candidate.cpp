struct Unit;

Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
void sub_0000000140130EF0(Unit* pUnit, Unit* pTarget);   // 0x0000000140130EF0

#pragma pack(push, 1)
struct Unk1400FFF50Packet
{
    unsigned char nHeader;                  // 0x00
    unsigned int dwUnitId;                  // 0x01
    unsigned int dwTargetId;                // 0x05
    unsigned char nTargetType;              // 0x09
};
#pragma pack(pop)

// 0x00000001400FFF50
void sub_00000001400FFF50(const Unk1400FFF50Packet* pPacket)
{
    unsigned int dwTargetId = pPacket->dwTargetId;
    unsigned char nTargetType = pPacket->nTargetType;
    Unit* pUnit = sub_000000014006DD30(pPacket->dwUnitId, 3);
    if (!pUnit)
        return;

    Unit* pTarget = sub_000000014006DD30(dwTargetId, nTargetType);
    if (pTarget)
        sub_0000000140130EF0(pUnit, pTarget);
}
