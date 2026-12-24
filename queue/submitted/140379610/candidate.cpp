// Reschedules a unit's animation events from a frame position on: drops its pending frame and end-of-animation events,
// then schedules an event for each flagged frame after the start and one for the animation's end.
#include "D2Assert.h"


struct D2GameStrc
{
    char unk0x000[0x170];
    int nGameFrame;                         // 0x170
};
struct UnitEvent
{
    unsigned char type;                     // 0x00
    char p01[0x37];
    UnitEvent* next;                        // 0x38
};
struct D2AnimSeqFrameStrc
{
    char unk0x00[5];
    unsigned char nEvent;                   // 0x05
};
struct D2AnimDataStrc
{
    char unk0x00[0x10];
    unsigned char aFrameFlags[144];         // 0x10
};
struct D2UnitStrc
{
    char unk0x000[0x40];
    D2AnimSeqFrameStrc* pAnimSeq;           // 0x040
    int dwSeqFrameCount;                     // 0x048
    char unk0x04C[8];
    int dwSeqSpeed;                         // 0x054
    char unk0x058[4];
    int nFrame;                             // 0x05C
    int nFramePrev;                         // 0x060
    int nFrameCountPrecise;                 // 0x064
    short nAnimationSpeed;                  // 0x068
    char unk0x06A[6];
    D2AnimDataStrc* pAnimData;              // 0x070
    char unk0x078[0xD0];
    UnitEvent* pLinkedUnits;                // 0x148
};

void sub_0000000140335020(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x0000000140335020
void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pArg, int nEvent, int a7, int a8);   // 0x0000000140336310

inline void RemoveEvents(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType)
{
    UnitEvent* pNext;
    for (UnitEvent* pEvent = pUnit->pLinkedUnits; pEvent; pEvent = pNext)
    {
        pNext = pEvent->next;
        if (pEvent->type == nType)
            sub_0000000140335020(pGame, pEvent);
    }
}

inline D2AnimSeqFrameStrc* GetAnimSeqFrame(D2UnitStrc* pUnit, int nPosition)
{
    return &pUnit->pAnimSeq[nPosition >> 8];
}

// 0x0000000140379610
void sub_0000000140379610(D2GameStrc* pGame, D2UnitStrc* pUnit, int nPosition, int nCounter)
{
    int nGameFrame = pGame->nGameFrame;
    if (pUnit)
    {
        RemoveEvents(pGame, pUnit, 0);
        RemoveEvents(pGame, pUnit, 1);
    }

    if (nPosition < 0)
        nPosition = 0;
    unsigned int nIndex = nPosition >> 8;

    int nRate;
    int nFrameCount;
    if (pUnit->pAnimSeq)
    {
        nRate = pUnit->dwSeqSpeed;
        nFrameCount = pUnit->dwSeqFrameCount;
    }
    else
    {
        nRate = pUnit->nAnimationSpeed;
        nFrameCount = pUnit->nFrameCountPrecise;
    }

    if (!nRate)
    {
        Event(pGame, pUnit, 1, pGame->nGameFrame + 1, nullptr, 0, 0, 0);
        return;
    }

    D2AnimDataStrc* pAnimData = pUnit->pAnimData;
    const long long nFirst = static_cast<int>(nIndex);
    int nNext = nPosition + nRate;
    if (nNext < nFrameCount)
    {
        long long nCurrent = nFirst;
        do
        {
            nPosition += nRate;
            nNext += nRate;
            ++nGameFrame;
            for (; nCurrent <= nPosition >> 8; ++nIndex, ++nCurrent)
            {
                int nEvent;
                if (pUnit->pAnimSeq)
                {
                    // Inferred: an empty loop here keeps the image's order for the sequence frame lookup.
                for (int nOnce = 1; nOnce; --nOnce) {}
                D2AnimSeqFrameStrc* pSeqFrame = GetAnimSeqFrame(pUnit, nIndex << 8);
                    D2_ASSERT(pSeqFrame);
                    nEvent = pSeqFrame->nEvent;
                }
                else
                {
                    nEvent = pAnimData->aFrameFlags[nCurrent];
                }

                if (nEvent && nCurrent > nFirst)
                {
                    switch (nEvent)
                    {
                    case 1:
                    case 2:
                    case 4:
                        Event(pGame, pUnit, 0, nGameFrame, nullptr, nEvent, nCounter, 0);
                        ++nCounter;
                        break;
                    case 3:
                        Event(pGame, pUnit, 0, nGameFrame, nullptr, 3, 0, 0);
                        break;
                    }
                }
            }
        } while (nNext < nFrameCount);
    }

    Event(pGame, pUnit, 1, (nGameFrame == pGame->nGameFrame ? nGameFrame + 1 : nGameFrame) + 1, nullptr, 0, 0, 0);
}
