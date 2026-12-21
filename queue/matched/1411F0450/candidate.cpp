struct IMessage_1411F0450
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};

struct Message_1411F0450
{
    void* pVtbl;                            // 0x00
    void* pUnknown;                         // 0x08
    unsigned int nHasBits;                  // 0x10
    char unk0x14[0x04];
    IMessage_1411F0450* pField1;            // 0x18
    IMessage_1411F0450* pField2;            // 0x20
    IMessage_1411F0450* pField3;            // 0x28
    IMessage_1411F0450* pField4;            // 0x30
};

extern Message_1411F0450* g_0000000141E0FC98;   // 0x0000000141E0FC98
// iblis: differs default instance pointer; its sub-messages stand in for unset fields

// IsInitialized: each present sub-message (or the default instance's) must be initialized.
// 0x00000001411F0450
bool sub_00000001411F0450(Message_1411F0450* pThis)
{
    if (*(unsigned char*)&pThis->nHasBits & 1)
    {
        IMessage_1411F0450* pField = pThis->pField1 ? pThis->pField1 : g_0000000141E0FC98->pField1;
        if (!pField->IsInitialized())
            return false;
    }
    if ((unsigned char)(pThis->nHasBits >> 1) & 1)
    {
        IMessage_1411F0450* pField = pThis->pField2 ? pThis->pField2 : g_0000000141E0FC98->pField2;
        if (!pField->IsInitialized())
            return false;
    }
    if ((unsigned char)(pThis->nHasBits >> 2) & 1)
    {
        IMessage_1411F0450* pField = pThis->pField3 ? pThis->pField3 : g_0000000141E0FC98->pField3;
        if (!pField->IsInitialized())
            return false;
    }
    if ((unsigned char)(pThis->nHasBits >> 3) & 1)
    {
        IMessage_1411F0450* pField = pThis->pField4 ? pThis->pField4 : g_0000000141E0FC98->pField4;
        if (!pField->IsInitialized())
            return false;
    }
    return true;
}
