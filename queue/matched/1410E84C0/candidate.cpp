// Writes a newline and flushes the stream (an endl): on a failed sync the stream's bad bit is set.
struct StreamBuffer_00000001410E84C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual int Sync();
};

struct StreamState_00000001410E84C0
{
    void* pUnk0x00;
    StreamBuffer_00000001410E84C0* pBuffer;   // 0x08
    int nState;                               // 0x10
};

struct Stream_1410E8510
{
    const int* pVbtable;   // [1] is the offset of the virtual base that holds the state

    StreamState_00000001410E84C0* State() { return (StreamState_00000001410E84C0*)((char*)this + pVbtable[1]); }
};

Stream_1410E8510* sub_00000001410E8510(Stream_1410E8510* pStream, char nChar);   // 0x00000001410E8510

// 0x00000001410E84C0
Stream_1410E8510* sub_00000001410E84C0(Stream_1410E8510* pStream)
{
    sub_00000001410E8510(pStream, '\n');
    StreamState_00000001410E84C0* pState = pStream->State();
    if (pState->pBuffer && pState->nState == 0)
    {
        if (pState->pBuffer->Sync() == -1)
            pStream->State()->nState |= 1;
    }
    return pStream;
}
