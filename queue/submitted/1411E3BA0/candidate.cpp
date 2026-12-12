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
extern Message* g_0000000141E0FD98;   // 0x0000000141E0FD98

// 0x00000001411E3BA0
bool sub_00000001411E3BA0(Message* pThis)
{
    if (pThis->nHasBits & 1)
    {
        IMessage* pOptions = pThis->pOptions ? pThis->pOptions : g_0000000141E0FD98->pOptions;
        if (!pOptions->IsInitialized())
            return false;
    }
    return true;
}
