#include "D2Assert.h"
#include <string.h>

// Sends packet 0x94 to a client: a unit's id and, for each of its skills, the skill's id and its level (capped at the
// data's highest level).
struct D2SkillsTxt_14035C2D0
{
    short nSkillId;                     // 0x00
};
struct Skill_14035C2D0
{
    D2SkillsTxt_14035C2D0* pSkillsTxt;  // 0x00
    Skill_14035C2D0* pNextSkill;        // 0x08
    char unk10[0x28];
    int nSkillLevel;                    // 0x38
};
struct SkillList_14035C2D0
{
    Skill_14035C2D0* pFirstSkill;       // 0x00
};
struct Unit_14035C2D0
{
    int nType;                          // 0x000
    int nClassId;                       // 0x004
    int nUnitId;                        // 0x008
    char unk00C[0xF4];
    SkillList_14035C2D0* pSkills;       // 0x100
    char unk108[0x1BD - 0x108];
    unsigned char nVersion;             // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0000[0x1500];
    int* pLimit_1500;                     // 0x1500
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;      // 0x00
    void* pUnused;                      // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct HeapInit_1407D0100;
HeapInit_1407D0100* sub_00000001407D0100();   // 0x00000001407D0100
struct IHeap_14035C2D0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);   // 0x08
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);                                          // 0x20
};
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141D0B100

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
    virtual void Send(int nTarget, StringRange_14035EB80* pName);   // 0x28
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30
struct Target_14035EB80
{
    int nId;                            // 0x00
};
void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10

#pragma pack(push, 1)
struct SkillEntry_14035C2D0
{
    short nSkillId;                     // 0x00
    unsigned char nLevel;               // 0x02
};
struct Packet_14035C2D0
{
    unsigned char nCommand;             // 0x00
    unsigned char nSkills;              // 0x01
    int nUnitId;                        // 0x02
    SkillEntry_14035C2D0 aSkills[1];    // 0x06
};
#pragma pack(pop)

static inline IHeap_14035C2D0* GetHeap_14035C2D0()
{
    sub_00000001407D0100();
    return reinterpret_cast<IHeap_14035C2D0*>((char*)&allocator);
}


static inline const int* GetMaxPtr_14035C2D0(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables->pLimit_1500;
}
// The skill's level, held between 0 and the data's highest level. Both are read again from memory where they are used.
static inline int GetSkillLevel_14035C2D0(Unit_14035C2D0* pUnit, Skill_14035C2D0* pSkill)
{
    unsigned char nVersion = pUnit->nVersion;
    const volatile int* pLevel = &pSkill->nSkillLevel;
    int nLevel = *pLevel;
    const int* pMax = GetMaxPtr_14035C2D0(nVersion);
    int nClamped = nLevel > 0 ? nLevel : 0;
    if (nClamped >= *pMax)
    {
        D2_ASSERT((unsigned char)(nVersion - 1) <= 2);
        nClamped = *(const volatile int*)pMax;
    }
    return nClamped;
}

// 0x000000014035C2D0
void sub_000000014035C2D0(Target_14035EB80* pClient, Unit_14035C2D0* pUnit)
{
    D2_ASSERT(pUnit);
    SkillList_14035C2D0* pSkills = pUnit->pSkills;
    D2_ASSERT(pSkills);
    int nSkills = 0;
    for (Skill_14035C2D0* pSkill = pSkills->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill)
        ++nSkills;
    unsigned long long nSize = sizeof(SkillEntry_14035C2D0) * ((unsigned long long)nSkills + 2);
    Packet_14035C2D0* pPacket = (Packet_14035C2D0*)GetHeap_14035C2D0()->Alloc(nSize, 1);
    memset(pPacket, 0, nSize);
    pPacket->nCommand = 0x94;
    SkillEntry_14035C2D0* pEntry = pPacket->aSkills;
    D2_ASSERT(nSkills < 256);
    pPacket->nSkills = (unsigned char)nSkills;
    pPacket->nUnitId = pUnit->nUnitId;
    for (Skill_14035C2D0* pSkill = pSkills->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill)
    {
        int nClamped = GetSkillLevel_14035C2D0(pUnit, pSkill);
        pEntry->nLevel = (unsigned char)nClamped;
        pEntry->nSkillId = pSkill->pSkillsTxt->nSkillId;
        ++pEntry;
    }
    if (pClient)
    {
        sub_000000014035FA10(pClient);
        StringRange_14035EB80 tRange = { (const char*)pPacket, (const char*)pPacket + nSize };
        reinterpret_cast<IEventSink_14035EB80*>(g_0000000141A04A30)->Send(pClient->nId, &tRange);
    }
    GetHeap_14035C2D0()->Free(pPacket);
}
