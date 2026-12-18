// 0x000000014057D5D0  D2Game\src\Skills\SkillMonst.cpp  (D2R)
// A monster skill that stops the sequence once the shifted animation frame is back at the start, and clears the
// action frame.
struct D2GameStrc;
struct D2UnitStrc;

void UNITS_GetShiftedFrameMetrics(D2UnitStrc* ptUnit, int* pFrameNo, int* pFrameCount);   // 0x0000000140349E70
void UNITS_SetSequenceSpeed(D2UnitStrc* pUnit, int nSpeed);   // 0x000000014034D9E0
void UNITS_ClearActionFrame(D2UnitStrc* pUnit);   // 0x0000000140348910

// 0x000000014057D5D0
int sub_000000014057D5D0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nSkillId, int nSkillLevel)
{
    int nFrameNo;
    int nFrameCount;
    UNITS_GetShiftedFrameMetrics(pUnit, &nFrameNo, &nFrameCount);
    if (nFrameNo <= 0)
    {
        UNITS_SetSequenceSpeed(pUnit, 0);
    }

    UNITS_ClearActionFrame(pUnit);

    return 1;
}
