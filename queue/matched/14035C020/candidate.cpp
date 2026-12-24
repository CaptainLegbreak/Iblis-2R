#include <cstring>
// 0x000000014035C020  send packet 0x21 (a unit's skill level) to the unit's client, or its owner's client for a monster
#include "D2Assert.h"

struct D2GameStrc;
struct Game_140291B00;
struct Entry_140291B00;
int sub_0000000140292180(Game_140291B00* pGame, Entry_140291B00* pEntry, int nFlags);   // 0x0000000140292180

struct D2SkillsTxt_14035C020
{
    short nSkillId;                         // 0x00
};
struct D2SkillStrc_14035C020
{
    D2SkillsTxt_14035C020* pSkillsTxt;      // 0x00
    D2SkillStrc_14035C020* pNextSkill;      // 0x08
    char pad10[0x34];
    int nOwnerGUID;                         // 0x44
};
struct D2SkillListStrc_14035C020
{
    D2SkillStrc_14035C020* pFirstSkill;     // 0x00
};

struct D2OwnerRefStrc
{
    char _unk0x00[0x60];
    D2GameStrc* pGame;                               // +0x60
    int nOwnerId;                                    // +0x68
    int nOwnerType;                                  // +0x6C
};
struct D2MonsterDataStrc
{
    char _unk0x00[0x38];
    D2OwnerRefStrc* pOwnerRef;                       // +0x38
};
struct Target_14035EB80;
struct D2PlayerDataStrc_14035C020
{
    char pad000[0xF0];
    Target_14035EB80* pClient;              // 0xF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char pad04[4];
    unsigned int dwUnitId;                  // 0x08
    char pad0C[4];
    void* pUnitData;                        // 0x10
    char pad18[0xE8];
    D2SkillListStrc_14035C020* pSkills;     // 0x100
};
D2UnitStrc* sub_00000001403772D0(D2GameStrc* game, int type, int id);   // 0x00000001403772D0

struct StringRange_14035EB80
{
    const char* pBegin;
    const char* pEnd;
};
struct IEventSink_14035EB80
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_14035EB80* pName);
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30
void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10

#pragma pack(push, 1)
struct Packet0x21_14035C020
{
    void SetUnitType(int n) { nUnitType = (unsigned char)n; }
    unsigned char nHeader;                  // 0x00
    unsigned char nUnitType;                // 0x01
    unsigned char nFlag;                    // 0x02
    unsigned int dwUnitId;                  // 0x03
    unsigned short nSkillId;                // 0x07
    unsigned char nBaseLevel;               // 0x09
    unsigned char nLevel;                   // 0x0A
    unsigned char nPad;                     // 0x0B
};
#pragma pack(pop)

struct ClientId_14035C020 { int nClientId; };

// Inferred: the parameter goes to its uses through a small class with a constructor. That leaves its argument slot free, and the
// image saves a register there.
template<class T>
struct ParamHold
{
    T v;

    ParamHold(T p) : v(p) {}
};

struct Sel { int t; int id; };
inline void SetByte(unsigned char& b, const int& n) { b = (unsigned char)n; }
inline int GetSwitch(D2UnitStrc* p) { switch (p->dwUnitType) { case 0: return 0; case 1: return 1; case 2: return 2; case 3: return 3; case 4: return 4; case 5: return 5; } return p->dwUnitType; }
inline int GetUnitType(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwUnitType : 6;
}

// 0x000000014035C020
void sub_000000014035C020(Target_14035EB80* pClient, D2UnitStrc* pUnit, unsigned short nSkillId, unsigned char nBaseLevel, unsigned char nFlag)
{
    ParamHold<unsigned short> t_nSkillId(nSkillId);
    if (!pUnit)
        return;
    if (!pClient)
    {
        if (pUnit->dwUnitType != 1 || !pUnit->pUnitData)
            return;
        D2OwnerRefStrc* pRef = ((D2MonsterDataStrc*)pUnit->pUnitData)->pOwnerRef;
        if (!pRef || !pRef->pGame)
            return;
        D2UnitStrc* pOwner = sub_00000001403772D0(pRef->pGame, pRef->nOwnerType, pRef->nOwnerId);
        if (!pOwner || pOwner->dwUnitType != 0)
            return;
        pClient = ((D2PlayerDataStrc_14035C020*)pOwner->pUnitData)->pClient;
        if (!pClient)
            return;
    }
    Packet0x21_14035C020 tPacket;
    unsigned int nType = pUnit->dwUnitType;
    unsigned int& r = nType;
    tPacket.nUnitType = (unsigned char)r;
    tPacket.nFlag = nFlag;
    tPacket.dwUnitId = pUnit->dwUnitId;
    tPacket.nHeader = 0x21;
    tPacket.nSkillId = t_nSkillId.v;
    tPacket.nBaseLevel = nBaseLevel;
    D2SkillStrc_14035C020* pSkill = nullptr;
    if (pUnit->pSkills)
    {
        for (pSkill = pUnit->pSkills->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill)
        {
            if (pSkill->pSkillsTxt->nSkillId == t_nSkillId.v && pSkill->nOwnerGUID == -1)
                break;
        }
    }
    if (pSkill)
    {
        tPacket.nLevel = (unsigned char)sub_0000000140292180((Game_140291B00*)pUnit, (Entry_140291B00*)pSkill, 0);
        tPacket.nPad = 0;
    }
    else
    {
        tPacket.nLevel = 0;
        tPacket.nPad = 0;
    }
    sub_000000014035FA10(pClient);
    const int nClientId = ((ClientId_14035C020*)pClient)->nClientId;
    StringRange_14035EB80 tRange = { (const char*)&tPacket, (const char*)&tPacket + sizeof(tPacket) };
    reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(nClientId, &tRange);
}
