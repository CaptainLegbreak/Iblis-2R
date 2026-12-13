// Generated protobuf IsInitialized: the sub-messages at 0x18 (has-bit 0) and 0x48 (has-bit 8), or the default
// instance's when unset, must themselves be initialized.

class Message_00000001412A2150
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized() const;
};

struct Msg_00000001412A2150
{
    void* pVtable;                          // 0x00
    void* pMetadata;                        // 0x08
    unsigned int nHasBits;                  // 0x10
    unsigned int nCachedSize;               // 0x14
    Message_00000001412A2150* pFirst;       // 0x18
    char pad20[0x28];
    Message_00000001412A2150* pSecond;      // 0x48
};

extern Msg_00000001412A2150* g_0000000141E10460;   // 0x0000000141E10460

// 0x00000001412A2150
bool sub_00000001412A2150(const Msg_00000001412A2150* pThis)
{
    if (pThis->nHasBits & 1)
    {
        const Message_00000001412A2150* pMessage = pThis->pFirst ? pThis->pFirst : g_0000000141E10460->pFirst;
        if (!pMessage->IsInitialized())
            return false;
    }
    bool bHasSecond = (pThis->nHasBits >> 8) & 1;
    if (bHasSecond)
    {
        const Message_00000001412A2150* pMessage = pThis->pSecond ? pThis->pSecond : g_0000000141E10460->pSecond;
        if (!pMessage->IsInitialized())
            return false;
    }
    return true;
}
