struct Sink_0000000141396DA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Write(void* pKey, void* pValue);
};

struct Owner_0000000141396DA0
{
    virtual bool IsEnabled();
    char aPad08[0x10];
    Sink_0000000141396DA0* pSink;   // 0x18
};

struct Forwarder_0000000141396DA0
{
    void* p0;
    Owner_0000000141396DA0* pOwner;   // 0x08
    void Forward(void** ppKey, void** ppValue);
};

// 0x0000000141396DA0
void Forwarder_0000000141396DA0::Forward(void** ppKey, void** ppValue)
{
    void* pValue = *ppValue;
    void* pKey = *ppKey;
    if (pValue && pOwner->IsEnabled())
        pOwner->pSink->Write(pKey, pValue);
}
