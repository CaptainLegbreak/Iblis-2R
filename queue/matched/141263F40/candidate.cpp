struct SubMessage_141263F40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized();
};

struct Message_141263F40
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int nHasBits;                  // 0x10
    SubMessage_141263F40* pFirst;                // 0x18
    SubMessage_141263F40* pSecond;               // 0x20
};

extern Message_141263F40* g_0000000141E10208;   // 0x0000000141E10208
// iblis: differs the default instance of this message; only its sub-message pointers are read here

// IsInitialized of a message with two optional sub-messages: each one that is set (or its default) must be
// initialized.
// 0x0000000141263F40
bool sub_0000000141263F40(const Message_141263F40* pThis)
{
    if (pThis->nHasBits & 1)
    {
        SubMessage_141263F40* pFirst = pThis->pFirst;
        if (!pFirst)
            pFirst = g_0000000141E10208->pFirst;
        if (!pFirst->IsInitialized())
            return false;
    }
    bool bHasSecond = (pThis->nHasBits >> 1) & 1;
    if (bHasSecond)
    {
        SubMessage_141263F40* pSecond = pThis->pSecond;
        if (!pSecond)
            pSecond = g_0000000141E10208->pSecond;
        if (!pSecond->IsInitialized())
            return false;
    }
    return true;
}
