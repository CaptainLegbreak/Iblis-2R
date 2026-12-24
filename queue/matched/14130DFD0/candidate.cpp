struct StreamBuf_14130DFD0
{
    virtual void Slot0();
    virtual void Lock();
};

struct Ostream_14130DFD0;

struct Ios_14130DFD0
{
    void* pVtbl;                            // 0x00
    void* p08;                              // 0x08
    int nState;                             // 0x10
    char pad14[0x48 - 0x14];
    StreamBuf_14130DFD0* pStreamBuf;        // 0x48
    Ostream_14130DFD0* pTie;                // 0x50
};

// An output stream: word 0 points at its virtual-base table, whose second entry is the offset of the ios part.
struct Ostream_14130DFD0
{
    const int* pVbtable;
    Ios_14130DFD0* Ios() { return reinterpret_cast<Ios_14130DFD0*>(reinterpret_cast<char*>(this) + pVbtable[1]); }
};

struct Sentry_14130DFD0
{
    Ostream_14130DFD0* pStream;             // 0x00
    bool bOk;                               // 0x08
};

Ostream_14130DFD0* sub_000000014130DE30(Ostream_14130DFD0* pThis);   // 0x000000014130DE30

// Output sentry constructor: locks the stream buffer, flushes a tied stream when the stream is good, and records
// whether the stream is good.
// 0x000000014130DFD0
Sentry_14130DFD0* sub_000000014130DFD0(Sentry_14130DFD0* pThis, Ostream_14130DFD0* pStream)
{
    pThis->pStream = pStream;
    StreamBuf_14130DFD0* pStreamBuf = pStream->Ios()->pStreamBuf;
    if (pStreamBuf)
        pStreamBuf->Lock();
    if (pStream->Ios()->nState != 0)
    {
        pThis->bOk = false;
        return pThis;
    }
    Ostream_14130DFD0* pTie = pStream->Ios()->pTie;
    if (!pTie || pTie == pStream)
    {
        pThis->bOk = true;
        return pThis;
    }
    sub_000000014130DE30((Ostream_14130DFD0*)(reinterpret_cast<char*>(pTie)));
    pThis->bOk = pStream->Ios()->nState == 0;
    return pThis;
}
