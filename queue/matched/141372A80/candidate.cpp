// iblis: std:c++17
// Forwards to the owner's handler: the empty key goes to slot 9, any other key with its looked-up entry to slot 11.
struct Key_141372A80
{
    unsigned int nHigh;   // 0x00
    unsigned int nLow;    // 0x04

    unsigned long long Value() const
    {
        return ((unsigned long long)nHigh << 32) | nLow;
    }
};

void* sub_000000014136E840(unsigned long long nKey);   // 0x000000014136E840

struct IHandler_141372A80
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

struct Owner_141372A80
{
    char unk0x00[0x30];
    IHandler_141372A80 tHandler;   // 0x30
};

struct Forwarder_141372A80
{
    void* pVtbl;                // 0x00
    Owner_141372A80* pOwner;    // 0x08
    void* pContext;             // 0x10

    void* Forward(const Key_141372A80& tKey);
};

// 0x0000000141372A80
void* Forwarder_141372A80::Forward(const Key_141372A80& tKey)
{
    if (tKey.nHigh == 0 && tKey.nLow == 0)
        return pOwner->tHandler.HandleEmpty(pContext, nullptr);
    return pOwner->tHandler.Handle(pContext, tKey.Value(), sub_000000014136E840(tKey.Value()));
}
