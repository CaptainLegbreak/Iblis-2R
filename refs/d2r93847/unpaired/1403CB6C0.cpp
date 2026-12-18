#include "D2Assert.h"

struct D2AnimSeqTxt
{
    unsigned short wSequence;
    unsigned char nMode;
    unsigned char nFrame;
    unsigned char nDirection;
    unsigned char nEvent;
};

// 0x00000001403CB6C0
void DATATBLS_ComputeSequenceAnimation(const D2AnimSeqTxt* pSequence, int nTargetFramePoint, int nCurrentFramePoint,
                                       unsigned int* pMode, unsigned int* pFrame, int* pDirection, int* pEvent)
{
    if (!pSequence)
    {
        *pMode = 0;
        *pFrame = 0;
        *pDirection = 0;
        *pEvent = 0;
        return;
    }
    {
        const int nTargetFrame = nTargetFramePoint >> 8;
        const int nCurrentFrame = nCurrentFramePoint >> 8;
        const D2AnimSeqTxt* pRecord = pSequence + static_cast<long long>(nTargetFrame);
#line 1746 "D2Common\\src\\DataTbls\\Sequence.cpp"
        D2_ASSERT(pRecord);
        *pMode = pRecord->nMode;
        *pFrame = pRecord->nFrame;
        *pDirection = pRecord->nDirection;

        if (nTargetFramePoint == nCurrentFramePoint)
        {
            *pEvent = pRecord->nEvent;
        }
        else
        {
            const int nNextFrame = nCurrentFrame + 1;
            *pEvent = 0;
            const D2AnimSeqTxt* pNext = &pSequence[nNextFrame];
            if (nNextFrame <= nTargetFrame)
            {
                unsigned long long nRemaining = static_cast<unsigned int>(nTargetFrame - nNextFrame + 1);
                do
                {
                    const unsigned char nEvent = pNext->nEvent;
                    if (nEvent != 0)
                        *pEvent = nEvent;
                    ++pNext;
                }
                while (--nRemaining);
            }
        }
    }

}
