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

extern Holder* g_0000000141E0FFA8;   // 0x0000000141E0FFA8

// 0x0000000141228090
bool sub_0000000141228090(const Holder* pHolder)
{
    if ((bool)((pHolder->nHasBits >> 1) & 1))
    {
        const Message* pMessage = pHolder->pFirst ? pHolder->pFirst : g_0000000141E0FFA8->pFirst;
        if (!pMessage->IsInitialized())
        {
            return false;
        }
    }
    return true;
}
