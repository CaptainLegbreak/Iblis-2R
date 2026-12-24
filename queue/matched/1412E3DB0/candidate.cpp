// iblis: std:c++17
// Forwards to the owner's handler: the empty key goes to slot 9, any other key with its looked-up entry to slot 11.
struct Key_1412E3DB0
{
    unsigned int nHigh;   // 0x00
    unsigned int nLow;    // 0x04

    unsigned long long Value() const
    {
        return ((unsigned long long)nHigh << 32) | nLow;
    }
};

void* sub_00000001412DFAF0(unsigned long long nKey);   // 0x00000001412DFAF0

struct IHandler_1412E3DB0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void* HandleEmpty(void* pContext, void* pEntry);
    virtual void Slot10();
    virtual void* Handle(void* pContext, unsigned long long nKey, void* pEntry);
};

struct Owner_1412E3DB0
{
    char unk0x00[0x30];
    IHandler_1412E3DB0 tHandler;   // 0x30
};

struct Forwarder_1412E3DB0
{
    void* pVtbl;                // 0x00
    Owner_1412E3DB0* pOwner;    // 0x08
    void* pContext;             // 0x10

    void* Forward(const Key_1412E3DB0& tKey);
};

// 0x00000001412E3DB0
void* Forwarder_1412E3DB0::Forward(const Key_1412E3DB0& tKey)
{
    if (tKey.nHigh == 0 && tKey.nLow == 0)
        return pOwner->tHandler.HandleEmpty(pContext, nullptr);
    return pOwner->tHandler.Handle(pContext, tKey.Value(), sub_00000001412DFAF0(tKey.Value()));
}
