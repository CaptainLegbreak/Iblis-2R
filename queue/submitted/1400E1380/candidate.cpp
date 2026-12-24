#include "D2Assert.h"

struct D2UnitStrc;

#pragma pack(push, 1)
struct Packet_1400E1380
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

struct SkillRecord_1400E1380
{
    short nSkillId;                         // 0x00
};

struct SkillNode_1400E1380
{
    SkillRecord_1400E1380* pRecord;         // 0x00
    SkillNode_1400E1380* pNext;             // 0x08
    char unk0x10[0x38];
    int nValue;                             // 0x48
    int nOwnerGUID;                         // 0x4C
};

struct SkillList_1400E1380
{
    SkillNode_1400E1380* pFirst;            // 0x00
};

struct Unit_1400E1380
{
    char unk0x00[0x100];
    SkillList_1400E1380* pSkills;           // 0x100
};

struct Unit;
// the client's units: one hash table of 128 lists for each unit type
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
inline Unit* CLIENT_FindUnit(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}

// Handles the skill value packet: finds the player's matching skill (one with no owner) and stores the packet's value.
// 0x00000001400E1380
void sub_00000001400E1380(Packet_1400E1380* pPacket)
{
    if (pPacket->bIgnore)
        return;

    const int nSkillId = pPacket->nSkillId;
    Unit_1400E1380* pUnit = (Unit_1400E1380*)CLIENT_FindUnit(pPacket->nUnitId, 0);
    if (!pUnit)
        return;

    SkillNode_1400E1380* pFound = nullptr;
    if (pUnit->pSkills)
    {
        for (SkillNode_1400E1380* pNode = pUnit->pSkills->pFirst; pNode; pNode = pNode->pNext)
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
