typedef unsigned char uint8_t;

struct sub_0000000140BC7BB0_Object;
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180
extern sub_0000000140BC7BB0_Object g_0000000141E152C0;   // 0x0000000141E152C0
extern _RTL_SRWLOCK g_0000000141E15358;   // 0x0000000141E15358

struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(uint8_t nVersion, int nId);   // 0x000000014006CD90
struct D2UnitStrc;
void sub_000000014029D1C0(D2UnitStrc* pUnit, int nState, int nArg);   // 0x000000014029D1C0
struct Unit;
void sub_000000014028F470(Unit*, int, int);   // 0x000000014028F470
struct Unit_140290290;
const int kNoOwner_14028FB20 = -1;
void sub_0000000140290290(Unit_140290290* pUnit, int nId, unsigned int nValue);   // 0x0000000140290290
// iblis: differs the owner id is unsigned: a signed -1 would be made from the zero before it
struct Unit_140290350;
void sub_0000000140290350(Unit_140290350* pUnit, int nId, unsigned int nValue);   // 0x0000000140290350
// iblis: differs the owner id is unsigned: a signed -1 would be made from the zero before it

struct SkillsTxt_14028FB20
{
    short nSkillId;                         // 0x00
    char unk0x02[0xB4 - 0x02];
    short nAuraState;                       // 0xB4
};

struct Skill_14028FB20
{
    SkillsTxt_14028FB20* pSkillsTxt;        // 0x00
    Skill_14028FB20* pNext;                 // 0x08
    char unk0x10[0x38 - 0x10];
    int nQuantity;                          // 0x38
    char unk0x3C[0x44 - 0x3C];
    int nOwnerGUID;                         // 0x44
};

struct SkillList_14028FB20
{
    Skill_14028FB20* pFirstSkill;           // 0x00
    Skill_14028FB20* pLeftSkill;            // 0x08
    Skill_14028FB20* pRightSkill;           // 0x10
    Skill_14028FB20* pUsedSkill;            // 0x18
};

struct Unit_14028FB20
{
    char unk0x000[0x100];
    SkillList_14028FB20* pSkills;           // 0x100
    char unk0x108[0xB5];
    uint8_t nVersion;                       // 0x1BD
};

inline bool IsOwnSkill_14028FB20(Skill_14028FB20* pSkill, int nSkillId)
{
    return pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == -1;
}

// Removes the unit's own copy of a skill (or one charge of it when bDecrement is set and more remain): its aura state
// is cleared, the left, right and used skill slots stop pointing at it, and the node goes back to the pool.
// 0x000000014028FB20
void sub_000000014028FB20(Unit_14028FB20* pUnit, int nSkillId, int bDecrement)
{
    if (!pUnit)
        return;
    SkillList_14028FB20* pList = pUnit->pSkills;
    if (!pList)
        return;
    Skill_14028FB20* pSkill = pList->pFirstSkill;
    if (!pSkill)
        return;

    SkillsTxt_14028FB20* pSkillsTxt = reinterpret_cast<SkillsTxt_14028FB20*>(sub_000000014006CD90(pUnit->nVersion, nSkillId));
    if (pSkillsTxt && pSkillsTxt->nAuraState > 0)
        sub_000000014029D1C0(reinterpret_cast<D2UnitStrc*>(pUnit), pSkillsTxt->nAuraState, 0);

    if (pList->pLeftSkill && nSkillId == pList->pLeftSkill->pSkillsTxt->nSkillId && pList->pLeftSkill->nOwnerGUID == -1)
        sub_0000000140290290(reinterpret_cast<Unit_140290290*>(pUnit), 0, kNoOwner_14028FB20);
    if (pList->pRightSkill && nSkillId == pList->pRightSkill->pSkillsTxt->nSkillId && pList->pRightSkill->nOwnerGUID == -1)
        sub_0000000140290350(reinterpret_cast<Unit_140290350*>(pUnit), 0, kNoOwner_14028FB20);
    if (pList->pUsedSkill && nSkillId == pList->pUsedSkill->pSkillsTxt->nSkillId && pList->pUsedSkill->nOwnerGUID == -1)
        pList->pUsedSkill = nullptr;

    Skill_14028FB20* pPrevious = nullptr;
    do
    {
        if (IsOwnSkill_14028FB20(pSkill, nSkillId))
        {
            if (!bDecrement || --pSkill->nQuantity <= 0)
            {
                if (pPrevious)
                    pPrevious->pNext = pSkill->pNext;
                else
                    pList->pFirstSkill = pSkill->pNext;
                AcquireSRWLockExclusive(&g_0000000141E15358);
                sub_0000000140BC8180(&g_0000000141E152C0, (char*)pSkill);
                ReleaseSRWLockExclusive(&g_0000000141E15358);
            }
            break;
        }
        pPrevious = pSkill;
        pSkill = pSkill->pNext;
    }
    while (pSkill);

    sub_000000014028F470(reinterpret_cast<Unit*>(pUnit), nSkillId, 0);
}
