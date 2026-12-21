// seekoff of a wide-character string stream buffer: raises the high-water mark to the end of what was written,
// works out the target position from the start, the current read or write position or the end, and hands it to
// seekpos. Seeking both areas from the current position, or with an unknown origin, fails with -1.

struct Pos_14143EAE0
{
    long long nOff;                     // 0x00
    long long nState;                   // 0x08

    Pos_14143EAE0() {}
    Pos_14143EAE0(long long nOffset) : nOff(nOffset) {}
};

class WideStringBuffer_14143EAE0
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual Pos_14143EAE0 SeekPos(Pos_14143EAE0 tPos, int nWhich);   // 0x18

    wchar_t* pGetFirst;                 // 0x08
    wchar_t* pGetNext;                  // 0x10
    void* unk0x18;
    wchar_t* pPutFirst;                 // 0x20
    wchar_t* pPutNext;                  // 0x28
    void* unk0x30;
    wchar_t* pBuffer;                   // 0x38
    unsigned long long nHigh;           // 0x40

    Pos_14143EAE0 SeekOff(long long nOff, int nWay, int nWhich);
};

// 0x000000014143EAE0
Pos_14143EAE0 WideStringBuffer_14143EAE0::SeekOff(long long nOff, int nWay, int nWhich)
{
    if ((nWhich & 0x18) == 0x18 && nWay == 1)
        return Pos_14143EAE0(-1);
    unsigned long long nWritten = pPutNext - pPutFirst;
    if (nWritten > nHigh)
    {
        nHigh = nWritten;
        pBuffer[nWritten] = 0;
    }
    Pos_14143EAE0 tPos;
    switch (nWay)
    {
    case 0:
        tPos.nOff = nOff;
        break;
    case 1:
        if (nWhich & 8)
            tPos.nOff = (pGetNext - pGetFirst) + nOff;
        else if (nWhich & 0x10)
            tPos.nOff = (pPutNext - pPutFirst) + nOff;
        break;
    case 2:
        tPos.nOff = nHigh + nOff;
        break;
    default:
        return Pos_14143EAE0(-1);
    }
    return SeekPos(tPos, nWhich);
}
