struct D2AnimSeqTxt;

struct D2UnitStrc
{
    unsigned char pad0000[0x40];
    D2AnimSeqTxt* pAnimSeq;
    int dwSeqFrameCount;
    int nSeqFramePrecise;
    unsigned char pad0050[8];
    unsigned int dwSeqMode;
    unsigned int nSeqCurrentFramePrecise;
    unsigned int nSeqPreviousFramePrecise;
    unsigned char pad0064[6];
    unsigned char nActionFrame;
};

void DATATBLS_ComputeSequenceAnimation(const D2AnimSeqTxt*, int, int, unsigned int*, unsigned int*, int*, int*); // 0x00000001403CB6C0

// 0x0000000140351970
int UNITS_UpdateSequenceFrame(D2UnitStrc* pUnit, int nOldFrame)
{
    const unsigned int nOldMode = pUnit->dwSeqMode;
    unsigned int nNewMode;
    unsigned int nFrame;
    int nDirection;
    int nAction;
    DATATBLS_ComputeSequenceAnimation(pUnit->pAnimSeq, pUnit->nSeqFramePrecise, nOldFrame, &nNewMode, &nFrame, &nDirection, &nAction);
    pUnit->nSeqPreviousFramePrecise = pUnit->nSeqCurrentFramePrecise;
    pUnit->dwSeqMode = nNewMode;
    pUnit->nSeqCurrentFramePrecise = nFrame << 8;
    pUnit->nActionFrame = static_cast<unsigned char>(nAction);
    return nNewMode != nOldMode;
}
