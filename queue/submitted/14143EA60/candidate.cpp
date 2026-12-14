struct Pos_000000014143EA60
{
    long long nOffset;                  // 0x00
    long long nState;                   // 0x08

    Pos_000000014143EA60(long long nOffsetIn) : nOffset(nOffsetIn) {}
};

struct WideBuffer_000000014143EA60
{
    void* pVtbl;
    wchar_t* pGetBase;                  // 0x08
    wchar_t* pGetPtr;                   // 0x10
    wchar_t* pGetEnd;                   // 0x18
    wchar_t* pPutBase;                  // 0x20
    wchar_t* pPutPtr;                   // 0x28
    wchar_t* pPutEnd;                   // 0x30
    wchar_t* pText;                     // 0x38
    unsigned long long nLength;         // 0x40

    Pos_000000014143EA60 SeekPos(Pos_000000014143EA60 tPos, int nMode);
};

// Wide string buffer seek to an absolute position: first extends the text to what has been written (terminating
// it), then moves the read position (mode 8) and/or the write position (mode 0x10); a position past either end fails
// with -1.
// 0x000000014143EA60
Pos_000000014143EA60 WideBuffer_000000014143EA60::SeekPos(Pos_000000014143EA60 tPos, int nMode)
{
    const unsigned long long nWritten = pPutPtr - pPutBase;
    if (nWritten > nLength)
    {
        pText[nWritten] = 0;
        nLength = nWritten;
    }
    if (nMode & 8)
    {
        wchar_t* pNext = pGetBase + tPos.nOffset;
        if (pNext > pGetEnd)
            return Pos_000000014143EA60(-1);
        pGetPtr = pNext;
    }
    if (nMode & 0x10)
    {
        wchar_t* pNext = pPutBase + tPos.nOffset;
        if (pNext > pPutEnd)
            return Pos_000000014143EA60(-1);
        pPutPtr = pNext;
    }
    return tPos;
}
