struct ICallable_00000001412CE3E0
{
    virtual void Slot0();
    virtual void Invoke();
};

struct Delegate_00000001412CE3E0
{
    unsigned long long nStorage;   // the target inline, or a heap pointer tagged with bit 0

    ICallable_00000001412CE3E0* Get(bool bHeap)
    {
        return bHeap ? (ICallable_00000001412CE3E0*)(nStorage & ~1ull) : (ICallable_00000001412CE3E0*)this;
    }
};

struct SharedPtr_1404881F0;
void sub_00000001404881F0(SharedPtr_1404881F0* pThis);   // 0x00000001404881F0

struct Owner_00000001412CE3E0
{
    char aUnk0x00[0x48];
    Delegate_00000001412CE3E0 tDelegate;   // 0x48
    char aUnk0x50[0xB0 - 0x50];
    char aPart[0xD9 - 0xB0];               // 0xB0
    bool bActive;                          // 0xD9
};

// 0x00000001412CE3E0
void sub_00000001412CE3E0(Owner_00000001412CE3E0* pThis)
{
    Delegate_00000001412CE3E0* pDelegate = &pThis->tDelegate;
    bool bHeap = (*(unsigned char*)pDelegate & 1) != 0;
    if (pDelegate->Get(bHeap))
        pDelegate->Get(bHeap)->Invoke();
    pThis->bActive = false;
    sub_00000001404881F0((SharedPtr_1404881F0*)pThis->aPart);
}
