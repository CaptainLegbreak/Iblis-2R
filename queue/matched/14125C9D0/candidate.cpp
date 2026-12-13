struct SubMessage_14125C9D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};

struct Message_14125C9D0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int nHasBits;                  // 0x10
    SubMessage_14125C9D0* pFirst;                // 0x18
    SubMessage_14125C9D0* pSecond;               // 0x20
};

extern Message_14125C9D0* g_0000000141E10180;   // 0x0000000141E10180
// iblis: differs the default instance of this message; only its sub-message pointers are read here

// IsInitialized of a message with two optional sub-messages: each one that is set (or its default) must be
// initialized.
// 0x000000014125C9D0
bool sub_000000014125C9D0(const Message_14125C9D0* pThis)
{
    if (pThis->nHasBits & 1)
    {
        SubMessage_14125C9D0* pFirst = pThis->pFirst;
        if (!pFirst)
            pFirst = g_0000000141E10180->pFirst;
        if (!pFirst->IsInitialized())
            return false;
    }
    bool bHasSecond = (pThis->nHasBits >> 1) & 1;
    if (bHasSecond)
    {
        SubMessage_14125C9D0* pSecond = pThis->pSecond;
        if (!pSecond)
            pSecond = g_0000000141E10180->pSecond;
        if (!pSecond->IsInitialized())
            return false;
    }
    return true;
}
