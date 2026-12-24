struct StreamBuf_1412A9420
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual int Uflow();                  // 0x40
    unsigned char* pBase;                 // 0x08
    unsigned char* pCur;                  // 0x10
    unsigned char* pEnd;                  // 0x18

    int Sbumpc()
    {
        if (pCur == pEnd)
            return Uflow();
        {
            const auto c = *pCur++;
            return c;
        }
    }
};

// The virtual base (stream state), found through the stream's virtual-base table.
struct Ios_1412A9420
{
    void* pVtbl;                          // 0x00
    StreamBuf_1412A9420* pBuf;            // 0x08
    unsigned int nState;                  // 0x10 (1 bad, 2 eof, 4 fail)
};

struct IStream_1412A9420
{
    const int* pVbtable;                  // 0x00
    long long nCount;                     // 0x08 (characters read by the last get)

    Ios_1412A9420* Ios() const
    {
        return reinterpret_cast<Ios_1412A9420*>((char*)this + pVbtable[1]);
    }
};

inline void Clear_1412A9420(Ios_1412A9420* pIos, unsigned int nState)
{
    pIos->nState = nState;
    if (!pIos->pBuf)
        pIos->nState = nState | 1;
}

inline void SetState_1412A9420(Ios_1412A9420* pIos, unsigned int nBits)
{
    Clear_1412A9420(pIos, pIos->nState | nBits);
}

// istream::get(): reads one character, setting eof (and fail when nothing was read); returns it or -1.
// 0x00000001412A9420
int sub_00000001412A9420(IStream_1412A9420* pThis)
{
    int c = -1;
    pThis->nCount = 0;
    if (pThis->Ios()->nState)
        SetState_1412A9420(pThis->Ios(), 4);
    if (!pThis->Ios()->nState)
    {
        c = pThis->Ios()->pBuf->Sbumpc();
        if (c == -1)
            SetState_1412A9420(pThis->Ios(), 2);
        else
            ++pThis->nCount;
    }
    if (!pThis->nCount)
        SetState_1412A9420(pThis->Ios(), 4);
    return c;
}
