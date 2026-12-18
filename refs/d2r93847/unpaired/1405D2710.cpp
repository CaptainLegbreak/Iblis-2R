// 0x00000001405D2710  D2Game\src\Ai\AiPet.cpp
// D2R-only (pet AI). The body of a per-skill callback (closure by pointer): for a skill the pet has at a positive
// level, builds an entry (skill id, level, 0x14033D900's value, the skill's +0x2D8) and adds it through 0x1405D2C20;
// a skill with the flag at 0x141D996D8 also adds 0x14033DA70's value to the running total at +0x6C.
// The +0x2D8 store appears in both branches: written once before the test, the compiler stores it before the flag
// load, where the original loads both fields first.

struct D2UnitStrc;
struct D2SkillStrc;
struct AiPetSkillList;

struct D2SkillsTxt
{
    unsigned char pad0000[0x24];
    unsigned char nFlags24;                            // +0x24
    unsigned char pad0025[0x2D8 - 0x25];
    unsigned char n2D8;                                // +0x2D8
};

struct AiPetSkillState
{
    unsigned char pad0000[0x1C];
    unsigned char n1C;                                 // +0x1C
    unsigned char pad001D[0x6C - 0x1D];
    int nTotal;                                        // +0x6C
};

struct AiPetSkillEntry
{
    void* p00;                                         // +0x00
    void* p08;                                         // +0x08
    unsigned int n10;                                  // +0x10
    int nSkillId;                                      // +0x14
    int nSkillLevel;                                   // +0x18
    int n1C;                                           // +0x1C
    int n20;                                           // +0x20
    unsigned char n24;                                 // +0x24
    unsigned char n25;                                 // +0x25
};

struct AiPetSkillContext
{
    D2UnitStrc** ppUnit;                               // +0x00
    AiPetSkillState* pState;                           // +0x08
    const unsigned char* pDataSet;                     // +0x10
    AiPetSkillList* pList;                             // +0x18
};

extern const unsigned char gInTownMask;   // 0x0000000141D996D8

int sub_000000014033D1E0_GetSkillLevel(D2UnitStrc* pUnit, D2SkillStrc* pSkill, unsigned char nValue, int nUnused);   // 0x000000014033D1E0
int sub_000000014033E080(D2SkillStrc* pSkill, const char* szFile, int nLine);   // 0x000000014033E080
int SKILLS_GetSkillMode(D2SkillStrc* pSkill);   // 0x000000014033D900
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x0000000140097790
int sub_000000014033DA70(D2UnitStrc* pUnit, int nSkillId);   // 0x000000014033DA70
void sub_00000001405D2C20(AiPetSkillList* pList, const AiPetSkillEntry* pEntry);   // 0x00000001405D2C20

// 0x00000001405D2710
void sub_00000001405D2710_AddSkill(AiPetSkillContext* pContext, D2SkillStrc* pSkill)
{
    const int nSkillLevel = sub_000000014033D1E0_GetSkillLevel(*pContext->ppUnit, pSkill, pContext->pState->n1C, 0);
    if (nSkillLevel <= 0)
    {
        return;
    }

    AiPetSkillEntry tEntry;
    tEntry.p00 = nullptr;
    tEntry.n10 = 0x80000000;
    tEntry.p08 = nullptr;
    tEntry.n20 = 0;
    tEntry.n24 = 0;
    tEntry.n25 = 0;
#line 1974 "D2Game\\src\\Ai\\AiPet.cpp"
    const int nSkillId = sub_000000014033E080(pSkill, __FILE__, __LINE__);
    tEntry.nSkillId = nSkillId;
    tEntry.nSkillLevel = nSkillLevel;
    tEntry.n1C = SKILLS_GetSkillMode(pSkill);
    const D2SkillsTxt* pSkillsTxt = SKILLS_GetSkillsTxtRecord(*pContext->pDataSet, nSkillId);
    if (pSkillsTxt)
    {
        if (pSkillsTxt->nFlags24 & gInTownMask)
        {
            tEntry.n24 = pSkillsTxt->n2D8;
            const int nValue = sub_000000014033DA70(*pContext->ppUnit, nSkillId);
            pContext->pState->nTotal += nValue;
        }
        else
        {
            tEntry.n24 = pSkillsTxt->n2D8;
        }
    }

    sub_00000001405D2C20(pContext->pList, &tEntry);
}
