// 0x0000000140217B90  Source/D2Client/Skills/Skills.cpp
// Client side of a timed skill state (state 185): at least the unit's record's +0x50 frames, scheduled through
// 0x140339E60 with the 0x140217FC0 callback, and the state's stat list expires with it.

struct D2UnitStrc;
struct D2StatListStrc;

struct D2Record0FCFC0
{
    char _unk0x00[0x50];
    int n50;                                         // +0x50
};

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
const D2Record0FCFC0* sub_00000001400FCFC0(unsigned char nDataSet, int nClassId);   // 0x00000001400FCFC0
int sub_000000014008F220();   // 0x000000014008F220
void sub_0000000140217FC0(D2UnitStrc* pUnit, int nParam);   // 0x0000000140217FC0
int sub_0000000140339E60(D2UnitStrc* pUnit, int nFrame, int nParam, void (*pfCallback)(D2UnitStrc*, int));   // 0x0000000140339E60
D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* pUnit, int nState);   // 0x00000001402F5940
void STATLIST_SetExpireFrame(D2StatListStrc* pStatList, int nExpireFrame);   // 0x00000001402F7AB0

// 0x0000000140217B90
void sub_0000000140217B90(D2UnitStrc* pUnit, int nFrames, int nParam)
{
#line 1299 "D2Client\\src\\Skills\\Skills.cpp"
    const int nClassId = UNITS_GetUnitClassId(pUnit, __FILE__, __LINE__);
    const unsigned char nDataSet = UNITS_GetDataSet(pUnit);
    const D2Record0FCFC0* pRecord = sub_00000001400FCFC0(nDataSet, nClassId);
    if (pRecord && pRecord->n50 > nFrames)
    {
        nFrames = pRecord->n50;
    }

    if (sub_0000000140339E60(pUnit, sub_000000014008F220() + 40 * nFrames, nParam, sub_0000000140217FC0))
    {
        D2StatListStrc* pStatList = STATLIST_GetStatListFromUnitAndState(pUnit, 185);
        if (pStatList)
        {
            STATLIST_SetExpireFrame(pStatList, nFrames);
        }
    }
}
