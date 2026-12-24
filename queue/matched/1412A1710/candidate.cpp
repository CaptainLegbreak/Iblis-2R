struct StreamBuf_1412A1710
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual int Underflow();
    unsigned char* pBegin;                  // 0x08
    unsigned char* pNext;                   // 0x10
    unsigned char* pEnd;                    // 0x18

    int GetC()
    {
        return pNext == pEnd ? Underflow() : *pNext;
    }
};

// The stream state shared through the virtual base: its buffer and the good/bad/fail/eof bits.
struct StreamBase_1412A1710
{
    void* p00;
    StreamBuf_1412A1710* pBuf;              // 0x08
    int nState;                             // 0x10

    void Clear(int nNewState)
    {
        nState = nNewState;
        if (!pBuf)
            nState = nNewState | 1;
    }
    void SetState(int nBits) { Clear(nState | nBits); }
};

struct InStream_1412A1710 : virtual StreamBase_1412A1710
{
    long long nCount;                       // 0x08

    int Peek();
};

// istream::peek: the next character without taking it, or -1 (failbit set when the stream was not good).
// 0x1412A1710
int InStream_1412A1710::Peek()
{
    nCount = 0;
    if (nState != 0)
        SetState(4);
    if (nState == 0)
    {
        int nChar = pBuf->GetC();
        if (nChar == -1)
            SetState(2);
        return nChar;
    }
    return -1;
}
