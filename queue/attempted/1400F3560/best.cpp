#include "D2Assert.h"
typedef unsigned char uint8_t;

struct SkillData_1400F3560
{
    char pad00[0x29];
    unsigned char nFlags29;              // 0x29
};
struct Skill_1400F3560
{
    SkillData_1400F3560* pData;          // 0x00
};
struct SkillList_1400F3560
{
    char pad00[0x18];
    Skill_1400F3560* pSkill;             // 0x18
};

struct Owner_1400F34E0
{
    unsigned char pad000[0x100];
    SkillList_1400F3560* pSkills;        // 0x100
    unsigned char pad108[0x1BD - 0x108];
    uint8_t nVersion;                    // 0x1BD
};

struct Record_1400F34E0
{
    unsigned char pad00[0x34];
    unsigned char nMode;                 // 0x34
};

struct sub_00000001400F3970_Object
{
    unsigned int nFlags;                 // 0x00
    unsigned char pad04[0x08 - 0x04];
    Owner_1400F34E0* pOwner;             // 0x08
    void* p10;                           // 0x10
    unsigned char pad18[0x28 - 0x18];
    short** ppValue;                     // 0x28
};

struct SlotFlag_0000000141E12221
{
    unsigned char bActive;
    char pad01[15];
};
extern SlotFlag_0000000141E12221 g_0000000141E12221[];   // 0x0000000141E12221
// iblis: differs read as the 16-byte slots it indexes, one flag each

unsigned int sub_00000001400744E0();   // 0x00000001400744E0
int sub_00000001400F3400(sub_00000001400F3970_Object* pObject);   // 0x00000001400F3400
int sub_0000000140075F80(Owner_1400F34E0* pOwner);   // 0x0000000140075F80
void* sub_000000014006CD90(uint8_t nVersion, int nValue);   // 0x000000014006CD90
void sub_00000001400F2E50(sub_00000001400F3970_Object* pObject);   // 0x00000001400F2E50

// 0x00000001400F3560
int sub_00000001400F3560(sub_00000001400F3970_Object* pObject, void* pEntry)
{
    Owner_1400F34E0* pOwner = pObject->pOwner;
    D2_ASSERT(pOwner);
    SkillList_1400F3560* pSkills = pOwner->pSkills;
    Skill_1400F3560* pSkill = !pSkills ? 0 : pSkills->pSkill;
    if (pObject->p10 && pSkill && (pSkill->pData->nFlags29 & 8))
        g_0000000141E12221[sub_00000001400744E0()].bActive = 0;
    short** ppValue = (short**)pEntry;
    if (sub_00000001400F3400(pObject))
    {
        pObject->ppValue = ppValue;
        if (sub_0000000140075F80(pObject->pOwner))
        {
            Record_1400F34E0* pRecord = (Record_1400F34E0*)sub_000000014006CD90(!pObject->pOwner ? 0 : pObject->pOwner->nVersion, !pObject->ppValue ? 0 : **pObject->ppValue);
            if (pRecord->nMode == 1 && !(pObject->nFlags & 0x40))
                pObject->nFlags |= 0x80;
            sub_00000001400F2E50(pObject);
        }
    }
    return 1;
}
