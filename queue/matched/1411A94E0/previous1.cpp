struct SubMessage_1411A94E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};

struct Message_1411A94E0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int nHasBits;                  // 0x10
    SubMessage_1411A94E0* pFirst;                // 0x18
    SubMessage_1411A94E0* pSecond;               // 0x20
};

extern Message_1411A94E0* g_0000000141E0FA40;   // 0x0000000141E0FA40
// iblis: differs the default instance of this message; only its sub-message pointers are read here

// IsInitialized of a message with two optional sub-messages: each one that is set (or its default) must be
// initialized.
// 0x00000001411A94E0
bool sub_00000001411A94E0(const Message_1411A94E0* pThis)
{
    if (pThis->nHasBits & 1)
    {
        SubMessage_1411A94E0* pFirst = pThis->pFirst;
        if (!pFirst)
            pFirst = g_0000000141E0FA40->pFirst;
        if (!pFirst->IsInitialized())
            return false;
    }
    bool bHasSecond = (pThis->nHasBits >> 1) & 1;
    if (bHasSecond)
    {
        SubMessage_1411A94E0* pSecond = pThis->pSecond;
        if (!pSecond)
            pSecond = g_0000000141E0FA40->pSecond;
        if (!pSecond->IsInitialized())
            return false;
    }
    return true;
}
