class Message
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsInitialized() const;
};

struct Holder
{
    void* pVtable;
    void* pMetadata;
    unsigned int nHasBits;
    unsigned int nCachedSize;
    Message* pFirst;
    Message* pSecond;
};

extern Holder* g_0000000141E10528;   // 0x0000000141E10528

// 0x00000001412BCFA0
bool sub_00000001412BCFA0(const Holder* pHolder)
{
    if ((bool)((pHolder->nHasBits >> 1) & 1))
    {
        const Message* pMessage = pHolder->pSecond ? pHolder->pSecond : g_0000000141E10528->pSecond;
        if (!pMessage->IsInitialized())
        {
            return false;
        }
    }
    return true;
}
