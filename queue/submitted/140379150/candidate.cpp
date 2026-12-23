#include "D2Assert.h"

struct D2GameStrc
{
    char _unk0x00[0x170];
    int dwGameFrame;                        // 0x170
};

struct D2AnimSeqTxt
{
    char _unk0x00[0x05];
    unsigned char nEvent;                   // 0x05
};

struct D2AnimDataRecordStrc
{
    char _unk0x00[0x10];
    unsigned char pFrameFlags[144];         // 0x10
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x40 - 0x04];
    D2AnimSeqTxt* pAnimSeq;                 // 0x40
    int dwSeqFrameCount;                    // 0x48
    char _unk0x4C[0x54 - 0x4C];
    int dwSeqSpeed;                         // 0x54
    char _unk0x58[0x5C - 0x58];
    int nCurrentFramePrecise;               // 0x5C
    int nPreviousFramePrecise;              // 0x60
    int nFrameCountPrecise;                // 0x64
    short nAnimationSpeed;                       // 0x68
    char _unk0x6A[0x70 - 0x6A];
    D2AnimDataRecordStrc* pAnimData;        // 0x70
};

int UNITS_GetFrameBonus(D2UnitStrc* pUnit);   // 0x0000000140282A30
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, unsigned int nExpireFrame, int nCustomId, int nCustomParam, int nFlags);   // 0x0000000140336780

// The helper defined inline has no call here: the link inlined it (body after Iblis-Codex).
inline void DATATBLS_GetSequenceEvent(D2AnimSeqTxt* pMonSeqTxt, int nSeqFramePoint, int* pEvent)
{
    if (!pMonSeqTxt)
    {
        *pEvent = 0;
        return;
    }

    D2AnimSeqTxt* pRecord = &pMonSeqTxt[static_cast<long long>(nSeqFramePoint) >> 8];
    D2_ASSERT(pRecord);
    *pEvent = pRecord->nEvent;
}

// Schedules the events of a unit's animation: its action frames and its end.
// After Iblis-Codex's SUNIT_ScheduleAnimationEvents.
// 0x0000000140379150
void SUNIT_ScheduleAnimationEvents(D2GameStrc* pGame, D2UnitStrc* pUnit)
{
    int nFrame = pGame->dwGameFrame;
    const int nFrameBonus = UNITS_GetFrameBonus(pUnit) << 8;
    int nAnimFrame = nFrameBonus;

    int nAnimSpeed;
    int nFrameCount;
    if (pUnit->pAnimSeq)
    {
        nAnimSpeed = pUnit->dwSeqSpeed;
        nFrameCount = pUnit->dwSeqFrameCount;
    }
    else
    {
        nAnimSpeed = pUnit->nAnimationSpeed;
        nFrameCount = pUnit->nFrameCountPrecise;
    }

    if (!nAnimSpeed)
    {
        EVENT_SetEvent(pGame, pUnit, 1, pGame->dwGameFrame + 1, 0, 0, 0);
        return;
    }

    D2AnimDataRecordStrc* pAnimData = pUnit->pAnimData;
    int nIndex = nFrameBonus >> 8;
    int nParam = 0;
    while (nAnimFrame + nAnimSpeed < nFrameCount)
    {
        ++nFrame;
        nAnimFrame += nAnimSpeed;
        for (int i = nAnimFrame >> 8; nIndex <= i; ++nIndex)
        {
            if (nIndex >= 144)
            {
                break;
            }

            D2AnimSeqTxt* pSequence = pUnit->pAnimSeq;
            int nEvent;
            if (pSequence)
            {
                DATATBLS_GetSequenceEvent(pSequence, nIndex << 8, &nEvent);
            }
            else
            {
                nEvent = pAnimData->pFrameFlags[nIndex];
            }

            if (nEvent)
            {
                switch (nEvent)
                {
                case 1:
                case 2:
                case 4:
                    EVENT_SetEvent(pGame, pUnit, 0, nFrame, nEvent, nParam, 0);
                    ++nParam;
                    break;

                case 3:
                    EVENT_SetEvent(pGame, pUnit, 0, nFrame, nEvent, 0, 0);
                    break;
                }
            }
        }
    }

    if (pUnit->dwUnitType == 0 && pUnit->pAnimSeq)
    {
        ++nFrame;
    }
    if (nFrame == pGame->dwGameFrame)
    {
        ++nFrame;
    }

    EVENT_SetEvent(pGame, pUnit, 1, nFrame + 1, 0, 0, 0);
    pUnit->nCurrentFramePrecise = 0;
    pUnit->nPreviousFramePrecise = 0;
}
