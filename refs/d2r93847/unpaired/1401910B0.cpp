// 0x00000001401910B0  Source/D2Client/Game/TargetingController.cpp
// D2R-only (controller targeting): whether a unit is within a range: its score from 0x14018B350 (by class id), or
// from 0x14018D6C0 when that has none (-1), is below the range.

struct D2UnitStrc;
struct TargetingController;

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
float sub_000000014018B350(TargetingController* pController, D2UnitStrc* pUnit, void* pData, int nClassId);   // 0x000000014018B350
float sub_000000014018D6C0(TargetingController* pController, D2UnitStrc* pUnit, void* pData);   // 0x000000014018D6C0

// 0x00000001401910B0
bool sub_00000001401910B0(TargetingController* pController, D2UnitStrc* pUnit, void* pData, float fRange)
{
#line 875 "D2Client\\src\\Game\\TargetingController.cpp"
    float fScore = sub_000000014018B350(pController, pUnit, pData, UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__));
    if (fScore == -1.0f)
    {
        fScore = sub_000000014018D6C0(pController, pUnit, pData);
    }

    return fRange > fScore;
}
