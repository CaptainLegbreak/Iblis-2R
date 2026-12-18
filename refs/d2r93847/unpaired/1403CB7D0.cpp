#include "D2Assert.h"

struct D2AnimSeqTxt
{
    unsigned short wSequence;
    unsigned char nMode;
    unsigned char nFrame;
    unsigned char nDirection;
    unsigned char nEvent;
};

// 0x00000001403CB7D0
void DATATBLS_GetSequenceEvent(const D2AnimSeqTxt* pSequence, int nFramePoint, int* pEvent)
{
    if (!pSequence)
    {
        *pEvent = 0;
        return;
    }

    const D2AnimSeqTxt* pRecord = &pSequence[nFramePoint >> 8];
#line 1777 "D2Common\\src\\DataTbls\\Sequence.cpp"
    D2_ASSERT(pRecord);
    *pEvent = pRecord->nEvent;
}
