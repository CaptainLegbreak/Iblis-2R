#include "D2Assert.h"

struct D2UnitStrc;

#pragma pack(push, 1)
struct Packet_1400FD5D0
{
    unsigned char nHeader;                  // 0x00
    unsigned char unk0x01[2];               // 0x01
    int nUnitId;                            // 0x03
    unsigned short nSkillId;                // 0x07
    unsigned char nValue;                   // 0x09
    unsigned char unk0x0A;                  // 0x0A
    unsigned char bIgnore;                  // 0x0B
};
#pragma pack(pop)

struct SkillRecord_1400FD5D0
{
    short nSkillId;                         // 0x00
};

struct SkillNode_1400FD5D0
{
    SkillRecord_1400FD5D0* pRecord;         // 0x00
    SkillNode_1400FD5D0* pNext;             // 0x08
    char unk0x10[0x30];
    int nValue;                             // 0x40
    int nOwnerGUID;                         // 0x44
};

struct SkillList_1400FD5D0
{
    SkillNode_1400FD5D0* pFirst;            // 0x00
};

struct Unit_1400FD5D0
{
    char unk0x00[0x100];
    SkillList_1400FD5D0* pSkills;           // 0x100
};

struct Unit;
Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30

// Handles the skill value packet: finds the player's matching skill (one with no owner) and stores the packet's value.
// 0x00000001400FD5D0
void sub_00000001400FD5D0(Packet_1400FD5D0* pPacket)
{
    if (pPacket->bIgnore)
        return;

    const int nSkillId = pPacket->nSkillId;
    Unit_1400FD5D0* pUnit = (Unit_1400FD5D0*)sub_000000014006DD30(pPacket->nUnitId, 0);
    if (!pUnit)
        return;

    SkillNode_1400FD5D0* pFound = nullptr;
    if (pUnit->pSkills)
    {
        for (SkillNode_1400FD5D0* pNode = pUnit->pSkills->pFirst; pNode; pNode = pNode->pNext)
        {
            if (pNode->pRecord->nSkillId == nSkillId && pNode->nOwnerGUID == -1)
            {
                pFound = pNode;
                break;
            }
        }
    }
    D2_ASSERT(pFound);
    pFound->nValue = pPacket->nValue;
}
