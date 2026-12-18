// 0x000000014018B580  Source/D2Client/Game/TargetingController.cpp
// D2R-only (controller targeting): whether a skill is usable for targeting: a usable id (0x14014A900 on the
// controller manager) whose Skills.txt record (from the local player's data tables, or the client's without a
// player) has flag bit 1 of +0x27. A member: the object in rcx is not used.

struct D2UnitStrc;
struct ControllerManager;

struct D2ClientGlobalsStrc
{
    char _unk0x000[0x9CF];
    unsigned char nDataFlag;                           // +0x9CF
};

struct D2SkillsTxt
{
    short nSkillId;                                  // +0x00
    char _unk0x02[0x25];
    unsigned char nFlags27;                          // +0x27
};

extern const unsigned int gdwBitMasks[32]; // 0x0000000141D996D0

ControllerManager* sub_0000000140144640();   // 0x0000000140144640
bool sub_000000014014A900(ControllerManager* pManager, int nId);   // 0x000000014014A900
int sub_000000014008B2D0_GetLocalPlayerId();   // 0x000000014008B2D0
D2UnitStrc* sub_000000014009A480_GetPlayer(int nUnitId);   // 0x000000014009A480
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
D2ClientGlobalsStrc* sub_0000000140076010_GetClientGlobals();   // 0x0000000140076010
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x0000000140097790

// 0x000000014018B580
bool sub_000000014018B580(void* pUnused, int nSkillId)
{
    ControllerManager* pManager = sub_0000000140144640();
    if (sub_000000014014A900(pManager, nSkillId))
    {
        const unsigned char nDataFlag = sub_000000014009A480_GetPlayer(sub_000000014008B2D0_GetLocalPlayerId())
            ? UNITS_GetDataSet(sub_000000014009A480_GetPlayer(sub_000000014008B2D0_GetLocalPlayerId()))
            : sub_0000000140076010_GetClientGlobals()->nDataFlag;
        const D2SkillsTxt* pSkillsTxtRecord = SKILLS_GetSkillsTxtRecord(nDataFlag, nSkillId);
        if (pSkillsTxtRecord && (pSkillsTxtRecord->nFlags27 & gdwBitMasks[1]))
        {
            return true;
        }
    }

    return false;
}
