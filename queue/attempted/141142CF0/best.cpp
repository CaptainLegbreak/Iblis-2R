struct StreamPos_141142CF0
{
    long long nOffset;
    int nState;

    StreamPos_141142CF0(long long n) : nOffset(n), nState(0) {}
    bool operator==(const StreamPos_141142CF0& other) const { return nOffset == other.nOffset; }
};

struct StreamBuf_141142CF0
{
    virtual void v00();
    virtual void v08();
    virtual StreamPos_141142CF0 SeekOff(long long nOffset, int nWay, int nWhich);   // 0x10
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual int Underflow();            // 0x38
    virtual int Uflow();                // 0x40

    unsigned char* pBack;               // 0x08
    unsigned char* pNext;               // 0x10
    unsigned char* pEnd;                // 0x18
    char pad0x20[0x38 - 0x20];
    void* pFile;                        // 0x38
    char pad0x40[0x5A - 0x40];
    unsigned char aPutBack[1];          // 0x5A
    unsigned char aPutBackEnd[5];       // 0x5B
    unsigned char* pSavedNext;          // 0x60
    unsigned char* pSavedEnd;           // 0x68

    int sub_0000000141142CF0(int nChar);

    int Bump()
    {
        if (pNext == pEnd)
            return Uflow();
        return *pNext++;
    }
};

// Puts a character back into the stream: steps back one (re-reading it from the file when the buffer has none) and,
// when it differs from the one wanted, keeps the buffer aside and reads from a one-character put-back buffer.
// 0x0000000141142CF0
int StreamBuf_141142CF0::sub_0000000141142CF0(int nChar)
{
    if (!pFile || pNext == aPutBack)
        return -1;
    int nPrev;
    if (pNext > pBack)
    {
        nPrev = *--pNext;
    }
    else
    {
        if (SeekOff(-1, 1, 0x18) == StreamPos_141142CF0(-1))
            return -1;
        nPrev = Underflow();
        if (nPrev == -1)
            return -1;
    }
    if (nPrev == nChar || nChar == -1)
        return nPrev;
    nPrev = Bump();
    if (nPrev != -1 && pNext == pEnd)
        Underflow();
    pSavedNext = pNext;
    pSavedEnd = pEnd;
    pEnd = aPutBackEnd;
    aPutBack[0] = (unsigned char)nChar;
    pBack = aPutBack;
    pNext = aPutBack;
    return nChar;
}
