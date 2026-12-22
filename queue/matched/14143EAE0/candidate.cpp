extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct Pos_14143EAE0
{
    long long nOffset;
    long long nState;

    Pos_14143EAE0() {}
    Pos_14143EAE0(long long nOffsetIn) : nOffset(nOffsetIn) {}
};

class StringBuf_14143EAE0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual Pos_14143EAE0 seekpos(Pos_14143EAE0 tPos, int nMode);

    Pos_14143EAE0 seekoff(long long nOffset, int nWay, int nMode);

    wchar_t* pGetBegin;                        // 0x08
    wchar_t* pGetNext;                         // 0x10
    char _unk0x18[0x8];                     // 0x18
    wchar_t* pPutBegin;                        // 0x20
    wchar_t* pPutNext;                         // 0x28
    char _unk0x30[0x8];                     // 0x30
    wchar_t* pText;                            // 0x38
    unsigned long long nTextSize;           // 0x40
};

// Seeks a wide-character buffer by an offset from the start, the current position or the end: commits the written length to the text,
// works out the absolute position and hands it to seekpos.
// 0x000000014143EAE0
Pos_14143EAE0 StringBuf_14143EAE0::seekoff(long long nOffset, int nWay, int nMode)
{
    if ((nMode & 0x18) == 0x18 && nWay == 1)
        return Pos_14143EAE0(-1);

    unsigned long long nWritten = pPutNext - pPutBegin;
    if (nWritten > nTextSize)
    {
        pText[nWritten] = 0;
        nTextSize = nWritten;
        // non-original: compiler barrier, keeps the original order of the statements around it
        _ReadWriteBarrier();
    }

    Pos_14143EAE0 tPosition;
    switch (nWay)
    {
    case 0:
        tPosition.nOffset = nOffset;
        break;
    case 1:
        if (nMode & 8)
            tPosition.nOffset = pGetNext - pGetBegin + nOffset;
        else if (nMode & 0x10)
            tPosition.nOffset = pPutNext - pPutBegin + nOffset;
        break;
    case 2:
        tPosition.nOffset = nTextSize + nOffset;
        break;
    default:
        return Pos_14143EAE0(-1);
    }
    return seekpos(tPosition, nMode);
}
