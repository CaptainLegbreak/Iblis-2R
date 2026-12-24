typedef unsigned char uint8_t;

struct sub_0000000140B4D810_Object;
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0
extern sub_0000000140B4D810_Object g_0000000141D26040;   // 0x0000000141D26040
extern _RTL_SRWLOCK g_0000000141D260D8;   // 0x0000000141D260D8

struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(uint8_t nVersion, int nId);   // 0x0000000140067390
struct D2UnitStrc;
void sub_00000001402554A0(D2UnitStrc* pUnit, int nState, int nArg);   // 0x00000001402554A0
struct Unit;
void sub_0000000140248460(Unit*, int, int);   // 0x0000000140248460
struct Unit_140249320;
const int kNoOwner_140248B10 = -1;
void sub_0000000140249320(Unit_140249320* pUnit, int nId, unsigned int nValue);   // 0x0000000140249320
// iblis: differs the owner id is unsigned: a signed -1 would be made from the zero before it
struct Unit_1402493E0;
void sub_00000001402493E0(Unit_1402493E0* pUnit, int nId, unsigned int nValue);   // 0x00000001402493E0
// iblis: differs the owner id is unsigned: a signed -1 would be made from the zero before it

struct SkillsTxt_140248B10
{
    short nSkillId;                         // 0x00
    char unk0x02[0xB4 - 0x02];
    short nAuraState;                       // 0xB4
};

struct Skill_140248B10
{
    SkillsTxt_140248B10* pSkillsTxt;        // 0x00
    Skill_140248B10* pNext;                 // 0x08
    char unk0x10[0x38 - 0x10];
    int nQuantity;                          // 0x38
    char unk0x3C[0x44 - 0x3C];
    int nOwnerGUID;                         // 0x44
};

struct SkillList_140248B10
{
    Skill_140248B10* pFirstSkill;           // 0x00
    Skill_140248B10* pLeftSkill;            // 0x08
    Skill_140248B10* pRightSkill;           // 0x10
    Skill_140248B10* pUsedSkill;            // 0x18
};

struct Unit_140248B10
{
    char unk0x000[0x100];
    SkillList_140248B10* pSkills;           // 0x100
    char unk0x108[0xB5];
    uint8_t nVersion;                       // 0x1BD
};

inline bool IsOwnSkill_140248B10(Skill_140248B10* pSkill, int nSkillId)
{
    return pSkill->pSkillsTxt->nSkillId == nSkillId && pSkill->nOwnerGUID == -1;
}

// Removes the unit's own copy of a skill (or one charge of it when bDecrement is set and more remain): its aura state
// is cleared, the left, right and used skill slots stop pointing at it, and the node goes back to the pool.
// 0x0000000140248B10
void sub_0000000140248B10(Unit_140248B10* pUnit, int nSkillId, int bDecrement)
{
    if (!pUnit)
        return;
    SkillList_140248B10* pList = pUnit->pSkills;
    if (!pList)
        return;
    Skill_140248B10* pSkill = pList->pFirstSkill;
    if (!pSkill)
        return;

    SkillsTxt_140248B10* pSkillsTxt = reinterpret_cast<SkillsTxt_140248B10*>(sub_0000000140067390(pUnit->nVersion, nSkillId));
    if (pSkillsTxt && pSkillsTxt->nAuraState > 0)
        sub_00000001402554A0(reinterpret_cast<D2UnitStrc*>(pUnit), pSkillsTxt->nAuraState, 0);

    if (pList->pLeftSkill && nSkillId == pList->pLeftSkill->pSkillsTxt->nSkillId && pList->pLeftSkill->nOwnerGUID == -1)
        sub_0000000140249320(reinterpret_cast<Unit_140249320*>(pUnit), 0, kNoOwner_140248B10);
    if (pList->pRightSkill && nSkillId == pList->pRightSkill->pSkillsTxt->nSkillId && pList->pRightSkill->nOwnerGUID == -1)
        sub_00000001402493E0(reinterpret_cast<Unit_1402493E0*>(pUnit), 0, kNoOwner_140248B10);
    if (pList->pUsedSkill && nSkillId == pList->pUsedSkill->pSkillsTxt->nSkillId && pList->pUsedSkill->nOwnerGUID == -1)
        pList->pUsedSkill = nullptr;

    Skill_140248B10* pPrevious = nullptr;
    do
    {
        if (IsOwnSkill_140248B10(pSkill, nSkillId))
        {
            if (!bDecrement || --pSkill->nQuantity <= 0)
            {
                if (pPrevious)
                    pPrevious->pNext = pSkill->pNext;
                else
                    pList->pFirstSkill = pSkill->pNext;
                AcquireSRWLockExclusive(&g_0000000141D260D8);
                sub_0000000140B4DDE0(&g_0000000141D26040, (char*)pSkill);
                ReleaseSRWLockExclusive(&g_0000000141D260D8);
            }
            break;
        }
        pPrevious = pSkill;
        pSkill = pSkill->pNext;
    }
    while (pSkill);

    sub_0000000140248460(reinterpret_cast<Unit*>(pUnit), nSkillId, 0);
}
