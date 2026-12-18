#include "D2Assert.h"

struct D2AnimSeqTxt;

struct D2UnitStrc
{
    unsigned char pad0000[0x40];
    const D2AnimSeqTxt* pAnimSeq;
    unsigned int dwSeqFrameCount;
    unsigned int dwSeqFrame;
    unsigned int dwSeqFrameMirror;
    unsigned int dwSeqSpeed;
    unsigned char pad0058[0xC];
    unsigned int dwFrameCountPrecise;
    unsigned char pad0068[0x124 - 0x68];
    unsigned int dwFlags;
};

enum : unsigned int
{
    UNITFLAG_SQGFXCHANGE = 0x4000
};

const D2AnimSeqTxt* DATATBLS_GetMonSeqTxtRecordFromUnit(const D2UnitStrc* pUnit); // 0x00000001403CB850
unsigned int DATATBLS_GetSeqFramePointsCount(const D2UnitStrc* pUnit); // 0x00000001403CB830
unsigned int DATATBLS_GetSeqFrameCount(const D2UnitStrc* pUnit); // 0x00000001403CB870
int UNITS_UpdateSequenceFrame(D2UnitStrc* pUnit, int nOldFrame); // 0x0000000140351970

// 0x000000014034D900
void UNITS_InitializeSequence(D2UnitStrc* pUnit)
{
#line 2827 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit);
    if (!pUnit)
        return;

    pUnit->pAnimSeq = DATATBLS_GetMonSeqTxtRecordFromUnit(pUnit);
#line 2835 "D2Common\\src\\Units\\Units.cpp"
    D2_ASSERT(pUnit->pAnimSeq);
    if (pUnit->pAnimSeq)
    {
        pUnit->dwSeqFrameCount = DATATBLS_GetSeqFramePointsCount(pUnit);
        pUnit->dwSeqFrame = 0;
        pUnit->dwSeqFrameMirror = 0;
        pUnit->dwSeqSpeed = 256;
        pUnit->dwFrameCountPrecise = DATATBLS_GetSeqFrameCount(pUnit) << 8;
        UNITS_UpdateSequenceFrame(pUnit, 0);
        pUnit->dwFlags |= UNITFLAG_SQGFXCHANGE;
    }
}
