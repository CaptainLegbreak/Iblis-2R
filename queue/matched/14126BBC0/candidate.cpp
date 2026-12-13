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
    volatile unsigned int nHasBits;
    unsigned int nCachedSize;
    Message* pFirst;
};

extern Holder* g_0000000141E10268;   // 0x0000000141E10268

// 0x000000014126BBC0
bool sub_000000014126BBC0(const Holder* pHolder)
{
    if (!(pHolder->nHasBits & 1))
    {
        return false;
    }

    const Message* pMessage = pHolder->pFirst ? pHolder->pFirst : g_0000000141E10268->pFirst;
    if (!pMessage->IsInitialized())
    {
        return false;
    }
    return true;
}
