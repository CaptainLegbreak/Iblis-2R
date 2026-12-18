// 0x000000014018D870  Source/D2Client/Game/TargetingController.cpp
// D2R-only (controller targeting): the score of a unit for a skill: for each class id in the controller's list
// (a blz::vector of ints at +0x1760) equal to the skill's Skills.txt class (+0x2C), the score 0x14018B350 gives;
// the first one that is not -1 wins, else the last tried (-1 when none matched).

struct D2UnitStrc;

struct D2SkillsTxt
{
    short nSkillId;                                  // +0x00
    char _unk0x02[0x2A];
    char nValue0x2C;                                 // +0x2C
};

struct IntVector
{
    int* pData;                                      // +0x00
    unsigned long long nSize;                        // +0x08
};

struct TargetingController
{
    char _unk0x0000[0x1760];
    IntVector tClassIds;                             // +0x1760
};

unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
const D2SkillsTxt* SKILLS_GetSkillsTxtRecord(unsigned char nDataSet, int nSkillId);   // 0x0000000140097790
float sub_000000014018B350(TargetingController* pController, D2UnitStrc* pUnit, void* pData, int nClassId);   // 0x000000014018B350

// 0x000000014018D870
float sub_000000014018D870(TargetingController* pController, D2UnitStrc* pUnit, void* pData, int nSkillId)
{
    float fScore = -1.0f;
    const int nClass = SKILLS_GetSkillsTxtRecord(UNITS_GetDataSet(pUnit), nSkillId)->nValue0x2C;
    for (int* pClassId = pController->tClassIds.pData; pClassId != pController->tClassIds.pData + pController->tClassIds.nSize; ++pClassId)
    {
        if (nClass == *pClassId)
        {
            fScore = sub_000000014018B350(pController, pUnit, pData, *pClassId);
            if (fScore != -1.0f)
            {
                return fScore;
            }
        }
    }

    return fScore;
}
