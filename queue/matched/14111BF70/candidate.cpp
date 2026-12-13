// Invokes the owner's delegate with a copy of its own value at +0x08, if the delegate is bound.
struct ICallable_000000014111BF70
{
    virtual void Slot0();
    virtual void Invoke(int& nValue);
};

struct Delegate_000000014111BF70
{
    unsigned long long nStorage;   // the target inline, or a heap pointer tagged with bit 0

    ICallable_000000014111BF70* Get(bool bHeap)
    {
        return bHeap ? (ICallable_000000014111BF70*)(nStorage & ~1ull) : (ICallable_000000014111BF70*)this;
    }
};

struct Owner_000000014111BF70
{
    void* pUnk0x00;
    int nValue;                            // 0x08
    char aUnk0x0C[0x2C];
    Delegate_000000014111BF70 tDelegate;   // 0x38
};

// 0x000000014111BF70
void sub_000000014111BF70(Owner_000000014111BF70* pThis)
{
    Delegate_000000014111BF70* pDelegate = &pThis->tDelegate;
    bool bHeap = (*(unsigned char*)pDelegate & 1) != 0;
    if (pDelegate->Get(bHeap))
    {
        int nValue = pThis->nValue;
        pDelegate->Get(bHeap)->Invoke(nValue);
    }
}

