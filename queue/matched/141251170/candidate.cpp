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
extern Message* g_0000000141E10138;   // 0x0000000141E10138

// 0x0000000141251170
bool sub_0000000141251170(Message* pThis)
{
    if (pThis->nHasBits & 1)
    {
        IMessage* pOptions = pThis->pOptions ? pThis->pOptions : g_0000000141E10138->pOptions;
        if (!pOptions->IsInitialized())
            return false;
    }
    return true;
}
