// Restarts a unit's animation at a frame: drops its pending frame and end-of-animation events, then schedules an event
// for each attack or sound frame (flags 1 to 4) the animation reaches and one for its end.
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
    int nSeqFrameCount;                     // 0x048
    char unk0x04C[8];
    int nSeqRate;                           // 0x054
    char unk0x058[4];
    int nFrame;                             // 0x05C
    int nFramePrev;                         // 0x060
    int nFrameCount;                        // 0x064
    short nAnimSpeed;                       // 0x068
    char unk0x06A[6];
    D2AnimDataStrc* pAnimData;              // 0x070
    char unk0x078[0xD0];
    UnitEvent* pLinkedUnits;                // 0x148
};

void sub_0000000140335020(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x0000000140335020
void sub_0000000140336310(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pArg, int nEvent, int a7, int a8);   // 0x0000000140336310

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

// 0x0000000140379390
void sub_0000000140379390(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrame)
{
    D2_ASSERT(pUnit);

    RemoveEvents(pGame, pUnit, 0);
    RemoveEvents(pGame, pUnit, 1);

    int nGameFrame = pGame->nGameFrame;
    const int nStartFrame = nFrame >= 0 ? nFrame : 0;
    int nPosition = nStartFrame << 8;
    pUnit->nFrame = nPosition;
    pUnit->nFramePrev = nPosition;

    int nRate;
    int nFrameCount;
    if (pUnit->pAnimSeq)
    {
        nRate = pUnit->nSeqRate;
        nFrameCount = pUnit->nSeqFrameCount;
    }
    else
    {
        nRate = pUnit->nAnimSpeed;
        nFrameCount = pUnit->nFrameCount;
    }

    if (!nRate)
    {
        sub_0000000140336310(pGame, pUnit, 1, pGame->nGameFrame + 1, nullptr, 0, 0, 0);
        return;
    }

    D2AnimDataStrc* pAnimData = pUnit->pAnimData;
    int nIndex = nStartFrame - 1 >= 0 ? nStartFrame - 1 : 0;
    while (nPosition + nRate < nFrameCount)
    {
        nPosition += nRate;
        ++nGameFrame;
        for (; nIndex <= nPosition >> 8; ++nIndex)
        {
            unsigned char nEvent;
            if (pUnit->pAnimSeq)
            {
                D2AnimSeqFrameStrc* pSeqFrame = GetAnimSeqFrame(pUnit, nIndex << 8);
                D2_ASSERT(pSeqFrame);
                nEvent = pSeqFrame->nEvent;
            }
            else
            {
                nEvent = pAnimData->aFrameFlags[nIndex];
            }

            if (nEvent)
            {
                switch (nEvent)
                {
                case 1:
                case 2:
                case 3:
                case 4:
                    sub_0000000140336310(pGame, pUnit, 0, nGameFrame, nullptr, nEvent, 0, 0);
                    break;
                }
            }
        }
    }

    sub_0000000140336310(pGame, pUnit, 1, (nGameFrame == pGame->nGameFrame ? nGameFrame + 1 : nGameFrame) + 1, nullptr, 0, 0, 0);
}
