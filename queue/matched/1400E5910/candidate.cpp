// Advances an animation's frame counter (8.8 fixed point) by the scaled speed: forward, backward for the
// reverse modes, clamped or looped by the sequence's per-direction frame count.
#include "D2Assert.h"

struct AnimData_1400E5910
{
    char pad0[0x98];
    int aFrames[12];                    // 0x98  frame count per direction, << 8
    unsigned char aLoop[0x21];          // 0xC8  loops per direction
    unsigned char aLoopStart[0x11];     // 0xE9  frame to loop back to per direction
    unsigned char bHold;                // 0xFA
};

struct AnimState_1400E5910
{
    int nUnknown0;                      // 0x00
    int nMode;                          // 0x04
    int nUnknown8;                      // 0x08
    unsigned int nDirection;            // 0x0C
    AnimData_1400E5910** ppData;        // 0x10
    char pad18[0x5C - 0x18];
    int nFrame;                         // 0x5C
    char pad60[0x68 - 0x60];
    short nSpeed;                       // 0x68
};

// 0x00000001400E5910
void sub_00000001400E5910(AnimState_1400E5910* pState, float fScale)
{
    AnimData_1400E5910* pData = *pState->ppData;
    int nFrames = pData->aFrames[pState->nDirection];
    if (nFrames <= 0x100)
        return;

    unsigned char bLoop = pData->aLoop[pState->nDirection];
    if (!bLoop)
    {
        if (pData->bHold)
        {
            if (pState->nDirection == 1)
            {
                int nLast = nFrames - 0x100;
                if (pState->nFrame < nLast)
                {
                    pState->nFrame += (int)(pState->nSpeed * fScale);
                    if (pState->nFrame > nLast)
                        pState->nFrame = nLast;
                }
                return;
            }
            if (pState->nDirection == 3)
            {
                if (pState->nFrame > 0)
                {
                    pState->nFrame -= (int)(pState->nSpeed * fScale);
                    if (pState->nFrame < 0)
                        pState->nFrame = 0;
                }
                return;
            }
            D2_ASSERT(false);
        }
        if (pState->nFrame >= nFrames - 0x100)
        {
            pState->nFrame = nFrames - 0x100;
            return;
        }
    }

    if (pState->nMode == 0xC)
    {
        pState->nFrame -= (int)(pState->nSpeed * fScale);
        if (pState->nFrame < 0)
            pState->nFrame += nFrames;
        return;
    }
    if (pState->nMode == 0xBD && pState->nDirection == 3)
    {
        pState->nFrame -= (int)(pState->nSpeed * fScale);
        if (pState->nFrame < 0)
            pState->nFrame = 0;
        return;
    }
    pState->nFrame += (int)(pState->nSpeed * fScale);
    if (pState->nFrame < nFrames)
        return;
    if (!bLoop)
        pState->nFrame = nFrames - 0x100;
    else
        pState->nFrame = (pData->aLoopStart[pState->nDirection] << 8) + pState->nFrame % nFrames;
}
