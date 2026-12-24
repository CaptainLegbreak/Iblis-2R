struct Unit;

Unit* sub_0000000140067470(int nUnitId, int nUnitType);   // 0x0000000140067470
void sub_000000014010FA00(Unit* pUnit, Unit* pTarget);   // 0x000000014010FA00

#pragma pack(push, 1)
struct Unk1400E3D70Packet
{
    unsigned char nHeader;                  // 0x00
    unsigned int dwUnitId;                  // 0x01
    unsigned int dwTargetId;                // 0x05
    unsigned char nTargetType;              // 0x09
};
#pragma pack(pop)

// 0x00000001400E3D70
void sub_00000001400E3D70(const Unk1400E3D70Packet* pPacket)
{
    unsigned int dwTargetId = pPacket->dwTargetId;
    unsigned char nTargetType = pPacket->nTargetType;
    Unit* pUnit = sub_0000000140067470(pPacket->dwUnitId, 3);
    if (!pUnit)
        return;

    Unit* pTarget = sub_0000000140067470(dwTargetId, nTargetType);
    if (pTarget)
        sub_000000014010FA00(pUnit, pTarget);
}
