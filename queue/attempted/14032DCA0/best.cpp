// Restarts a unit's animation at a frame: drops its pending frame and end-of-animation events, then schedules an event
// for each attack or sound frame (flags 1 to 4) the animation reaches and one for its end.
#include "D2Assert.h"


static __forceinline int VanishingLoop(int n) { int r = 0; for (int i = 0; i < n; ++i) r += i; return r; }
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
template<class T> struct ArgClass_E { T n; __forceinline ArgClass_E(const ArgClass_E& o) : n(o.n) {} };
template<class T> __forceinline T ArgCopy_E(const T& r) { return ArgClass_E<T>((const ArgClass_E<T>&)r).n; }
template<class T> __forceinline T ArgValue_E(T v) { return v; }
template<class T> struct Par_E { T n; __forceinline Par_E(T x) : n(x) {} };
template<class T> __forceinline T SampleA_E(const T& r) { const T n = r; _ReadWriteBarrier(); return n; }
template<class T> __forceinline T SampleB_E(const T& r) { _ReadWriteBarrier(); return r; }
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

void sub_00000001402EB5B0(D2GameStrc* pGame, UnitEvent* pEvent);   // 0x00000001402EB5B0
void sub_00000001402EC000(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, Par_E<void*> pArg, int nEvent, int a7, int a8);   // 0x00000001402EC000
// iblis: differs the argument is passed as a small class

inline void RemoveEvents(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType)
{
    UnitEvent* pNext;
    { UnitEvent* pEvent = pUnit->pLinkedUnits; if ( pEvent) do
    {
        pNext = pEvent->next;
        if (pEvent->type == nType)
            sub_00000001402EB5B0(pGame, pEvent);
         pEvent = pNext;
    } while ( pEvent); }
            VanishingLoop(1);
}

inline D2AnimSeqFrameStrc* GetAnimSeqFrame(D2UnitStrc* pUnit, int nPosition)
{
    return &pUnit->pAnimSeq[nPosition >> 8];
}

// 0x000000014032DCA0
void sub_000000014032DCA0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nFrame)
{ D2UnitStrc*& l_pUnit = pUnit; int l_nFrame = nFrame;
    D2_ASSERT(l_pUnit);

    RemoveEvents(pGame, l_pUnit, 0);
    RemoveEvents(pGame, l_pUnit, 1);

    int nGameFrame = pGame->nGameFrame;

    struct W_nPosition_1 { int v; }; W_nPosition_1 w_nPosition; w_nPosition.v = (l_nFrame >= 0 ? l_nFrame : 0) << 8; int nPosition = w_nPosition.v;
    l_pUnit->nFrame = nPosition;
    l_pUnit->nFramePrev = nPosition;

    int nRate;
    int nFrameCount;
    if (l_pUnit->pAnimSeq)
    {
        nRate = l_pUnit->nSeqRate;
        nFrameCount = l_pUnit->nSeqFrameCount;
    }
    else
    {
        nRate = l_pUnit->nAnimSpeed;
        nFrameCount = l_pUnit->nFrameCount;
            for (int nTwice = 0; nTwice < 2; ++nTwice) {}
    }

    if (!nRate)
    {
        { auto t_3582 = pGame->nGameFrame + 1; sub_00000001402EC000(pGame, l_pUnit, 1, t_3582, nullptr, 0, 0, 0); }
        return;
    }


    struct W_nIndex_1 { unsigned int v; }; W_nIndex_1 w_nIndex; w_nIndex.v = (l_nFrame >= 0 ? l_nFrame : 0) - 1 >= 0 ? (l_nFrame >= 0 ? l_nFrame : 0) - 1 : 0; unsigned int nIndex = w_nIndex.v;
    int nNext = nPosition + nRate;
    if (nNext < nFrameCount)
    {
        long long nCurrent = static_cast<int>(nIndex);
        do
        {
            nPosition += nRate;
            nNext += nRate;
            ++nGameFrame;
            for (; nCurrent <= nPosition >> 8; ++nIndex, ++nCurrent)
            {
                int nEvent;
                if (l_pUnit->pAnimSeq)
                {
                    // Inferred: an empty loop here keeps the image's order for the sequence frame lookup.
                    for (int nOnce = 1; nOnce; --nOnce) {}
                    D2AnimSeqFrameStrc* pSeqFrame = GetAnimSeqFrame(l_pUnit, nIndex << 8);
                    D2_ASSERT(pSeqFrame);
                    nEvent = pSeqFrame->nEvent;
                }
                else
                {
                    nEvent = (l_pUnit->pAnimData)->aFrameFlags[nCurrent];
                }

                if (nEvent)
                {
                    switch (nEvent)
                    {
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                        sub_00000001402EC000(pGame, l_pUnit, 0, nGameFrame, nullptr, nEvent, 0, 0);
                        break;
                    }
                }
            }
            VanishingLoop(1);
        } while (nNext < nFrameCount);
    }

    { auto t_4209 = (nGameFrame == pGame->nGameFrame ? nGameFrame + 1 : nGameFrame) + 1; sub_00000001402EC000(pGame, l_pUnit, 1, t_4209, nullptr, 0, 0, 0); }
}
