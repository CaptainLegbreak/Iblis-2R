struct IMessage
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};
struct Message
{
    void* pVtbl;
    void* p8;
    unsigned char nHasBits;
    IMessage* pOptions;
};
extern Message* g_0000000141E0FEC0;   // 0x0000000141E0FEC0

// 0x000000014120F660
bool sub_000000014120F660(Message* pThis)
{
    if (pThis->nHasBits & 1)
    {
        IMessage* pOptions = pThis->pOptions ? pThis->pOptions : g_0000000141E0FEC0->pOptions;
        if (!pOptions->IsInitialized())
            return false;
    }
    return true;
}
