#include "D2Assert.h"
#include <string.h>

// Sends packet 0x94 to a client: a unit's id and, for each of its skills, the skill's id and its level (capped at the
// data's highest level).
struct D2SkillsTxt_140311080
{
    short nSkillId;                     // 0x00
};
struct Skill_140311080
{
    D2SkillsTxt_140311080* pSkillsTxt;  // 0x00
    Skill_140311080* pNextSkill;        // 0x08
    char unk10[0x30];
    int nSkillLevel;                    // 0x38
};
struct SkillList_140311080
{
    Skill_140311080* pFirstSkill;       // 0x00
};
struct Unit_140311080
{
    int nType;                          // 0x000
    int nClassId;                       // 0x004
    int nUnitId;                        // 0x008
    char unk00C[0xF4];
    SkillList_140311080* pSkills;       // 0x100
    char unk108[0x1BD - 0x108];
    unsigned char nVersion;             // 0x1BD
};
struct D2DataTablesStrc
{
    char unk0000[0x14E0];
    int* pLimit_1500;                     // 0x1500
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;      // 0x00
    void* pUnused;                      // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct HeapInit_14075F1C0;
HeapInit_14075F1C0* sub_000000014075F1C0();   // 0x000000014075F1C0
struct IHeap_140311080
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);   // 0x08
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);                                          // 0x20
};
struct IAllocator_415AEB00;
extern IAllocator_415AEB00 allocator;   // 0x0000000141C1BEE0

struct StringRange_140313930
{
    const char* pBegin;
    const char* pEnd;
};
struct IEventSink_140313930
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_140313930* pName);   // 0x28
};
extern char g_0000000141915830[];   // 0x0000000141915830
struct Target_140313930
{
    int nId;                            // 0x00
};
void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0

#pragma pack(push, 1)
struct SkillEntry_140311080
{
    short nSkillId;                     // 0x00
    unsigned char nLevel;               // 0x02
};
struct Packet_140311080
{
    unsigned char nCommand;             // 0x00
    unsigned char nSkills;              // 0x01
    int nUnitId;                        // 0x02
    SkillEntry_140311080 aSkills[1];    // 0x06
};
#pragma pack(pop)

static inline IHeap_140311080* GetHeap_140311080()
{
    sub_000000014075F1C0();
    return reinterpret_cast<IHeap_140311080*>((char*)&allocator);
}


static inline const int* GetMaxPtr_140311080(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables->pLimit_1500;
}
// The skill's level, held between 0 and the data's highest level. Both are read again from memory where they are used.
static inline int GetSkillLevel_140311080(Unit_140311080* pUnit, Skill_140311080* pSkill)
{
    unsigned char nVersion = pUnit->nVersion;
    const volatile int* pLevel = &pSkill->nSkillLevel;
    int nLevel = *pLevel;
    const int* pMax = GetMaxPtr_140311080(nVersion);
    int nClamped = nLevel > 0 ? nLevel : 0;
    if (nClamped >= *pMax)
    {
        D2_ASSERT((unsigned char)(nVersion - 1) <= 2);
        nClamped = *(const volatile int*)pMax;
    }
    return nClamped;
}

// 0x0000000140311080
void sub_0000000140311080(Target_140313930* pClient, Unit_140311080* pUnit)
{
    D2_ASSERT(pUnit);
    SkillList_140311080* pSkills = pUnit->pSkills;
    D2_ASSERT(pSkills);
    int nSkills = 0;
    for (Skill_140311080* pSkill = pSkills->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill)
        ++nSkills;
    unsigned long long nSize = sizeof(SkillEntry_140311080) * ((unsigned long long)nSkills + 2);
    Packet_140311080* pPacket = (Packet_140311080*)GetHeap_140311080()->Alloc(nSize, 1);
    memset(pPacket, 0, nSize);
    pPacket->nCommand = 0x94;
    SkillEntry_140311080* pEntry = pPacket->aSkills;
    D2_ASSERT(nSkills < 256);
    pPacket->nSkills = (unsigned char)nSkills;
    pPacket->nUnitId = pUnit->nUnitId;
    for (Skill_140311080* pSkill = pSkills->pFirstSkill; pSkill; pSkill = pSkill->pNextSkill)
    {
        int nClamped = GetSkillLevel_140311080(pUnit, pSkill);
        pEntry->nLevel = (unsigned char)nClamped;
        pEntry->nSkillId = pSkill->pSkillsTxt->nSkillId;
        ++pEntry;
    }
    if (pClient)
    {
        sub_00000001403147B0(pClient);
        StringRange_140313930 tRange = { (const char*)pPacket, (const char*)pPacket + nSize };
        reinterpret_cast<IEventSink_140313930*>(g_0000000141915830)->Send(pClient->nId, &tRange);
    }
    GetHeap_140311080()->Free(pPacket);
}
