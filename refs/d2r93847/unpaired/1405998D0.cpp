// 0x00000001405998D0  D2Game\src\Ai\AiColossal.cpp
// D2R-only (Colossal AI). Whether an Ancient may act now: a pending reset (+0x1A6D0 of the game's Colossal state)
// is applied through 0x140599720 first and allows it; the Ancients (monster classes 745, 747 and 746) are allowed
// only while their own counter is 1; any other unit is allowed.

struct ColossalState
{
    char _unk0x00000[0x1A6C4];
    int nPhase745;                                     // +0x1A6C4
    int nPhase746;                                     // +0x1A6C8
    int nPhase747;                                     // +0x1A6CC
    bool bResetPending;                                // +0x1A6D0
};

struct ColossalUnit
{
    char _unk0x00[0x04];
    unsigned short wClassId;                           // +0x04 (the low half of dwClassId)
};

void sub_0000000140599720(ColossalState* pState);   // 0x0000000140599720

// 0x00000001405998D0
bool sub_00000001405998D0(ColossalState* pState, ColossalUnit* pUnit)
{
    if (pState->bResetPending)
    {
        sub_0000000140599720(pState);
        pState->bResetPending = false;
        return true;
    }

    if (pUnit->wClassId == 745)
    {
        if (pState->nPhase745 != 1)
            return false;
    }
    else if (pUnit->wClassId == 747)
    {
        if (pState->nPhase747 != 1)
            return false;
    }
    else if (pUnit->wClassId == 746)
    {
        if (pState->nPhase746 != 1)
            return false;
    }
    return true;
}
