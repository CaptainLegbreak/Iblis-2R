struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    void clear()
    {
        if (nSize > 0)
        {
            pData[0] = 0;
            nSize = 0;
        }
    }
    void push_back(char c)
    {
        const unsigned long long n = nSize + 1;
        reserve(n);
        pData[nSize] = c;
        pData[n] = 0;
        nSize = n;
    }
};
struct StreamBuf_1412A9420
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual int Underflow();                // 0x38
    virtual int Uflow();                    // 0x40
    unsigned char* pBase;                   // 0x08
    unsigned char* pCur;                    // 0x10
    unsigned char* pEnd;                    // 0x18

    int Sgetc()
    {
        if (pCur == pEnd)
            return Underflow();
        return *pCur;
    }
    int Sbumpc()
    {
        if (pCur == pEnd)
            return Uflow();
        {
            const auto c = *pCur++;
            return c;
        }
    }
    int Snextc()
    {
        if (Sbumpc() == -1)
            return -1;
        return Sgetc();
    }
};
// The virtual base (stream state), found through the stream's virtual-base table.
struct Ios_1412A9420
{
    void* pVtbl;                            // 0x00
    StreamBuf_1412A9420* pBuf;              // 0x08
    unsigned int nState;                    // 0x10 (1 bad, 2 eof, 4 fail)

    void Clear(unsigned int n)
    {
        nState = n;
        if (!pBuf)
            nState = n | 1;
    }
    void SetState(unsigned int nBits) { Clear(nState | nBits); }
};
struct IStream_1412A9420
{
    const int* pVbtable;                    // 0x00
    long long nCount;                       // 0x08

    Ios_1412A9420* Ios() const { return reinterpret_cast<Ios_1412A9420*>((char*)this + pVbtable[1]); }
};
struct Sentry_140A36140
{
    bool bOk;

    Sentry_140A36140(IStream_1412A9420& tStream, bool bNoSkip);   // 0x0000000140A36140
};
inline bool IsSpace_1412999C0(char c) { return c == ' ' || (c >= '\t' && c <= '\r'); }

// Reads a word: the characters up to the next blank.
// 0x00000001412999C0
IStream_1412A9420& sub_00000001412999C0(IStream_1412A9420& tStream, String_1400357E0& tText)
{
    Sentry_140A36140 tSentry(tStream, false);
    if (tSentry.bOk)
    {
        tText.clear();
        int c = tStream.Ios()->pBuf->Sgetc();
        for (;;)
        {
            if (c == -1)
            {
                tStream.Ios()->SetState(2);
                break;
            }
            if (IsSpace_1412999C0((char)c))
                break;
            tText.push_back((char)c);
            c = tStream.Ios()->pBuf->Snextc();
        }
    }
    if (tText.nSize == 0)
        tStream.Ios()->SetState(4);
    return tStream;
}
