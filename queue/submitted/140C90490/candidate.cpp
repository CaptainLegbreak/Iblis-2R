struct State_14012DB00
{
    unsigned char _unk0x00[1];
    bool bActive;   // +0x01
};

extern State_14012DB00* g_00000001418FC7B8;   // 0x00000001418FC7B8
extern unsigned long long g_00000001418FC7C0;   // 0x00000001418FC7C0

struct Listener_140C90490
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Reset();   // 0x38
    char pad8[0x50 - 8];
    bool bEnabled;          // 0x50
};

struct Owner_140C90490
{
    char pad0[0x58];
    Listener_140C90490** ppListeners;   // 0x58
    long long nListeners;               // 0x60
};

// The bytes of the shared state block.
struct Bytes_140C90490
{
    unsigned long long nBytes;
    unsigned char* pBytes;

    unsigned char* begin() const { return pBytes; }
    unsigned char* end() const { return pBytes + nBytes; }
};

// Resets every enabled listener, then clears the shared state block.
// 0x0000000140C90490
void sub_0000000140C90490(Owner_140C90490* pOwner)
{
    Listener_140C90490** ppEnd = pOwner->ppListeners + pOwner->nListeners;
    for (Listener_140C90490** ppListener = pOwner->ppListeners; ppListener != ppEnd; ++ppListener)
    {
        if ((*ppListener)->bEnabled)
            (*ppListener)->Reset();
    }
    for (unsigned char& nByte : Bytes_140C90490{ g_00000001418FC7C0, reinterpret_cast<unsigned char*>(g_00000001418FC7B8) })
        nByte = 0;
}
