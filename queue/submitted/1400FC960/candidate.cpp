struct D2UnitStrc
{
    char unk0x00[0x1BD];
    unsigned char tableIndex;               // 0x1BD
};
D2UnitStrc* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30

struct Record_1401B7560
{
    char aData[0x2EC];
};
Record_1401B7560* sub_000000014006CD90(unsigned char nVersion, int nId);   // 0x000000014006CD90

void sub_00000001401BAC20(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nSkill, int nLevel, int nX, int nY, int nFlag);   // 0x00000001401BAC20
void sub_00000001401BA7E0(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nSkill, int nLevel, int nX, int nY, unsigned char nFlag);   // 0x00000001401BA7E0

#pragma pack(push, 1)
struct Packet_1400FC960
{
    unsigned char nHeader;                  // 0x00
    unsigned char nFlag;                    // 0x01
    short nSkill;                           // 0x02
    short nLevel;                           // 0x04
    unsigned char nUnitType;                // 0x06
    int nUnitId;                            // 0x07
    unsigned char nTargetType;              // 0x0B
    int nTargetId;                          // 0x0C
    int nX;                                 // 0x10
    int nY;                                 // 0x14
};
#pragma pack(pop)

// Handles a skill packet: finds the caster and its target and starts the skill, aimed or not by the skill's flag.
// 0x00000001400FC960
void sub_00000001400FC960(const Packet_1400FC960* pPacket)
{
    D2UnitStrc* pUnit = sub_000000014006DD30(pPacket->nUnitId, pPacket->nUnitType);
    if (!pUnit)
        return;
    D2UnitStrc* pTarget = sub_000000014006DD30(pPacket->nTargetId, pPacket->nTargetType);
    int nSkill = pPacket->nSkill;
    int nX = pPacket->nX;
    int nY = pPacket->nY;
    int nLevel = pPacket->nLevel;
    Record_1401B7560* pRecord = sub_000000014006CD90(pUnit->tableIndex, nSkill);
    if (!pRecord)
        return;
    if (pRecord->aData[0x24] & 4)
        sub_00000001401BAC20(pUnit, pTarget, nSkill, nLevel, nX, nY, pPacket->nFlag);
    else
        sub_00000001401BA7E0(pUnit, pTarget, nSkill, nLevel, nX, nY, pPacket->nFlag);
}
