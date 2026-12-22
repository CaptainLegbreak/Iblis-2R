struct StreamBuf_14139CE30
{
    virtual void Slot0();
    virtual void Lock();
    virtual void Unlock();                  // 0x10
    virtual void Slot18(); virtual void Slot20(); virtual void Slot28(); virtual void Slot30();
    virtual void Slot38(); virtual void Slot40(); virtual void Slot48(); virtual void Slot50();
    virtual void Slot58(); virtual void Slot60();
    virtual int Sync();                     // 0x68
};

struct Ostream_14139CE30;

struct Ios_14139CE30
{
    void* pVtbl;                            // 0x00
    void* p08;                              // 0x08
    int nState;                             // 0x10
    char pad14[0x04];
    int nFlags;                             // 0x18: 2 is unitbuf
    char pad1C[0x48 - 0x1C];
    StreamBuf_14139CE30* pStreamBuf;        // 0x48
    Ostream_14139CE30* pTie;                // 0x50
};

void sub_0000000141358570(void* pStream, int nState);   // 0x0000000141358570

// An output stream: word 0 points at its virtual-base table, whose second entry is the offset of the ios part.
struct Ostream_14139CE30
{
    const int* pVbtable;
    Ios_14139CE30* Ios() { return reinterpret_cast<Ios_14139CE30*>(reinterpret_cast<char*>(this) + pVbtable[1]); }

    // ostream::_Osfx: flush a unitbuf stream that is still good.
    __forceinline void Osfx()
    {
        if (Ios()->nState == 0 && (Ios()->nFlags & 2))
        {
            if (Ios()->pStreamBuf->Sync() == -1)
                sub_0000000141358570(Ios(), Ios()->nState | 4);
        }
    }
};

struct Sentry_14139CE30
{
    Ostream_14139CE30* pStream;             // 0x00
    bool bOk;                               // 0x08

    __forceinline ~Sentry_14139CE30()
    {
        pStream->Osfx();
        StreamBuf_14139CE30* pStreamBuf = pStream->Ios()->pStreamBuf;
        if (pStreamBuf)
            pStreamBuf->Unlock();
    }
};
Sentry_14139CE30* sub_000000014139CE30(Sentry_14139CE30* pThis, Ostream_14139CE30* pStream);   // 0x000000014139CE30

// ostream::flush: syncs the stream buffer under a sentry, setting badbit when that fails.
// 0x000000014139CC90
Ostream_14139CE30* sub_000000014139CC90(Ostream_14139CE30* pThis)
{
    StreamBuf_14139CE30* pStreamBuf = pThis->Ios()->pStreamBuf;
    if (pStreamBuf)
    {
        Sentry_14139CE30 tSentry;
        sub_000000014139CE30(&tSentry, pThis);
        if (tSentry.bOk && pStreamBuf->Sync() == -1)
            sub_0000000141358570(pThis->Ios(), pThis->Ios()->nState | 4);
    }
    return pThis;
}
