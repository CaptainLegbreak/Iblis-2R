struct D2UnitStrc
{
    char unk0x00[0x1BD];
    unsigned char tableIndex;               // 0x1BD
};
// the client's units: one hash table of 128 lists for each unit type
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
D2UnitStrc* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline D2UnitStrc* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}

struct Record_1401B7560
{
    char aData[0x2EC];
};
Record_1401B7560* sub_0000000140067390(unsigned char nVersion, int nId);   // 0x0000000140067390

void SKILLS_DoSkill(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nSkill, int nLevel, int nX, int nY, int nFlag);   // 0x0000000140183810
void sub_0000000140183470(D2UnitStrc* pUnit, D2UnitStrc* pTarget, int nSkill, int nLevel, int nX, int nY, unsigned char nFlag);   // 0x0000000140183470

#pragma pack(push, 1)
struct Packet_1400E0670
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
// 0x00000001400E0670
void sub_00000001400E0670(const Packet_1400E0670* pPacket)
{
    D2UnitStrc* pUnit = CLIENT_FindUnit(pPacket->nUnitId, pPacket->nUnitType);
    if (!pUnit)
        return;
    D2UnitStrc* pTarget = CLIENT_FindUnit(pPacket->nTargetId, pPacket->nTargetType);
    int nSkill = pPacket->nSkill;
    int nX = pPacket->nX;
    int nY = pPacket->nY;
    int nLevel = pPacket->nLevel;
    Record_1401B7560* pRecord = sub_0000000140067390(pUnit->tableIndex, nSkill);
    if (!pRecord)
        return;
    if (pRecord->aData[0x24] & 4)
        SKILLS_DoSkill(pUnit, pTarget, nSkill, nLevel, nX, nY, pPacket->nFlag);
    else
        sub_0000000140183470(pUnit, pTarget, nSkill, nLevel, nX, nY, pPacket->nFlag);
}
