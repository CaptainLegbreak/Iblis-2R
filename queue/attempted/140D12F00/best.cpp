extern "C" void* memset(void* pDst, int nValue, unsigned long long nSize);

struct State_140158B10
{
    unsigned char _unk0x00[1];
    bool bActive;   // +0x01
};

extern State_140158B10* g_00000001419EB828;   // 0x00000001419EB828
extern unsigned long long g_00000001419EB830;   // 0x00000001419EB830

struct Listener_140D12F00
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

struct Owner_140D12F00
{
    char pad0[0x58];
    Listener_140D12F00** ppListeners;   // 0x58
    long long nListeners;               // 0x60
};

// Resets every enabled listener, then clears the shared state block (its size checked against wrapping).
// 0x0000000140D12F00
void sub_0000000140D12F00(Owner_140D12F00* pOwner)
{
    Listener_140D12F00** ppEnd = pOwner->ppListeners + pOwner->nListeners;
    for (Listener_140D12F00** ppListener = pOwner->ppListeners; ppListener != ppEnd; ++ppListener)
    {
        if ((*ppListener)->bEnabled)
            (*ppListener)->Reset();
    }
    unsigned long long nSize = g_00000001419EB830;
    char* pBegin = reinterpret_cast<char*>(g_00000001419EB828);
    char* pEnd = pBegin + nSize;
    unsigned long long nClear = pBegin > pEnd ? 0 : nSize;
    if (nClear)
        memset(pBegin, 0, nClear);
}
