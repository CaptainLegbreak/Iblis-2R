extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct Pos_1403263E0
{
    long long nOffset;
    long long nState;

    Pos_1403263E0() {}
    Pos_1403263E0(long long nOffsetIn) : nOffset(nOffsetIn) {}
};

class StringBuf_1403263E0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual Pos_1403263E0 seekpos(Pos_1403263E0 tPos, int nMode);

    Pos_1403263E0 seekoff(long long nOffset, int nWay, int nMode);

    char* pGetBegin;                        // 0x08
    char* pGetNext;                         // 0x10
    char _unk0x18[0x8];                     // 0x18
    char* pPutBegin;                        // 0x20
    char* pPutNext;                         // 0x28
    char _unk0x30[0x8];                     // 0x30
    char* pText;                            // 0x38
    unsigned long long nTextSize;           // 0x40
};

// Seeks by an offset from the start, the current position or the end: commits the written length to the text,
// works out the absolute position and hands it to seekpos.
// 0x00000001403263E0
Pos_1403263E0 StringBuf_1403263E0::seekoff(long long nOffset, int nWay, int nMode)
{
    if ((nMode & 0x18) == 0x18 && nWay == 1)
        return Pos_1403263E0(-1);

    unsigned long long nWritten = pPutNext - pPutBegin;
    if (nWritten > nTextSize)
    {
        pText[nWritten] = 0;
        nTextSize = nWritten;
    // non-original: compiler barrier, keeps the original order of the statements around it
    _ReadWriteBarrier();
    }

    Pos_1403263E0 tPosition;
    switch (nWay)
    {
    case 0:
        tPosition.nOffset = nOffset;
        break;
    case 1:
        if (nMode & 8)
            tPosition.nOffset = pGetNext - pGetBegin + nOffset;
        else if (nMode & 0x10)
            tPosition.nOffset = nOffset - (long long)pPutBegin + (long long)pPutNext;
        break;
    case 2:
        tPosition.nOffset = nTextSize + nOffset;
        break;
    default:
        return Pos_1403263E0(-1);
    }
    return seekpos(tPosition, nMode);
}
