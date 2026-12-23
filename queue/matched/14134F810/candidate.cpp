struct ICallable_000000014134F810
{
    virtual void Slot0();
    virtual void Invoke();
};

struct Delegate_000000014134F810
{
    unsigned long long nStorage;   // the target inline, or a heap pointer tagged with bit 0

    ICallable_000000014134F810* Get(bool bHeap)
    {
        return bHeap ? (ICallable_000000014134F810*)(nStorage & ~1ull) : (ICallable_000000014134F810*)this;
    }
};

struct SharedPtr_1404D4910;
void sub_00000001404D4910(SharedPtr_1404D4910* pThis);   // 0x00000001404D4910

struct Owner_000000014134F810
{
    char aUnk0x00[0x48];
    Delegate_000000014134F810 tDelegate;   // 0x48
    char aUnk0x50[0xB0 - 0x50];
    char aPart[0xD9 - 0xB0];               // 0xB0
    bool bActive;                          // 0xD9
};

// 0x000000014134F810
void sub_000000014134F810(Owner_000000014134F810* pThis)
{
    Delegate_000000014134F810* pDelegate = &pThis->tDelegate;
    bool bHeap = (*(unsigned char*)pDelegate & 1) != 0;
    if (pDelegate->Get(bHeap))
        pDelegate->Get(bHeap)->Invoke();
    pThis->bActive = false;
    sub_00000001404D4910((SharedPtr_1404D4910*)pThis->aPart);
}
