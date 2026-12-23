#include "D2Assert.h"

// UNITS_StopSequence (1.14d 0x00623E00 in Source/D2Common/UNITS/Units.cpp, body from Iblis-Codex), D2R form: the
// step is scaled by a rate, a pass of the frame count wraps with a remainder, and the unit's last-frame flag is kept.

struct D2AnimSeqTxt;
struct D2AnimDataRecordStrc
{
    char _unk0x00[0x10];
    unsigned char pFrameFlags[144];         // 0x10
};
struct D2UnitStrc
{
    char _unk0x00[0x40];
    D2AnimSeqTxt* pAnimSeq;                 // 0x40
    int dwSeqFrameCount;                    // 0x48
    int n4C;                                // 0x4C
    int n50;                                // 0x50
    int dwSeqSpeed;                         // 0x54
    char _unk0x58[0x4];
    int nCurrentFramePrecise;               // 0x5C
    int nPreviousFramePrecise;              // 0x60
    int nFrameCountPrecise;                 // 0x64
    short nAnimationSpeed;                  // 0x68
    unsigned char n6A;                      // 0x6A
    char _unk0x6B[0x5];
    D2AnimDataRecordStrc* pAnimData;        // 0x70
    char _unk0x78[0xAC];
    unsigned int dwFlags;                   // 0x124
    unsigned int secondaryFlags;            // 0x128
};

int sub_000000014027F640(D2UnitStrc* pUnit, int nOldFrame);   // 0x000000014027F640
int UNITS_GetFrameBonus(D2UnitStrc* pUnit);   // 0x0000000140282A30

inline void StopSequence_SetActionFrame(D2UnitStrc* pUnit, int nFrame)
{
    if (pUnit->pAnimData && nFrame < 144)
    {
        switch (pUnit->pAnimData->pFrameFlags[nFrame])
        {
        case 1:
        case 2:
        case 3:
        case 4:
            pUnit->n6A = pUnit->pAnimData->pFrameFlags[nFrame];
            break;
        }
    }
}

inline void UNITS_SetLastFrameFlag(D2UnitStrc* pUnit, bool bSet)
{
    if (bSet)
        pUnit->secondaryFlags |= 0x8000000;
    else
        pUnit->secondaryFlags &= ~0x8000000;
}

// 0x000000014027F7E0
void sub_000000014027F7E0(D2UnitStrc* pUnit, float fRate)
{
    D2_ASSERT(pUnit);
    pUnit->n6A = 0;

    if (pUnit->pAnimSeq)
    {
        pUnit->dwFlags &= ~0x4000;
        const int nOldFrame = pUnit->n4C;
        pUnit->n50 = nOldFrame;
        const unsigned int nStep = (unsigned int)(pUnit->dwSeqSpeed * fRate);
        pUnit->n4C = nOldFrame + nStep;
        if (pUnit->n4C >= pUnit->dwSeqFrameCount)
            pUnit->n4C %= pUnit->dwSeqFrameCount;
        pUnit->nFrameCountPrecise -= nStep;
        if (sub_000000014027F640(pUnit, nOldFrame))
            pUnit->dwFlags |= 0x4000;

        UNITS_SetLastFrameFlag(pUnit, pUnit->nFrameCountPrecise <= 0);
    }
    else
    {
        pUnit->nPreviousFramePrecise = pUnit->nCurrentFramePrecise;
        int nFrame = pUnit->nCurrentFramePrecise >> 8;
        if (pUnit->nAnimationSpeed >= 0x100)
            nFrame++;

        pUnit->nCurrentFramePrecise += (unsigned int)(pUnit->nAnimationSpeed * fRate);

        UNITS_SetLastFrameFlag(pUnit, pUnit->nAnimationSpeed + pUnit->nCurrentFramePrecise >= pUnit->nFrameCountPrecise);

        if (pUnit->nCurrentFramePrecise >= pUnit->nFrameCountPrecise && pUnit->nFrameCountPrecise)
        {
            for (int i = nFrame; i < pUnit->nFrameCountPrecise >> 8; i++)
                StopSequence_SetActionFrame(pUnit, i);

            nFrame = 0;
            pUnit->nCurrentFramePrecise = pUnit->nCurrentFramePrecise % pUnit->nFrameCountPrecise + (UNITS_GetFrameBonus(pUnit) << 8);
        }

        const int nLastFrameReached = pUnit->nCurrentFramePrecise >> 8;
        for (int i = nFrame; i <= nLastFrameReached; i++)
            StopSequence_SetActionFrame(pUnit, i);
    }
}
