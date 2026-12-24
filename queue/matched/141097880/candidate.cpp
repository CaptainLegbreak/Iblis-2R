// Invokes the owner's delegate with a copy of its own value at +0x08, if the delegate is bound.
struct ICallable_0000000141097880
{
    virtual void Slot0();
    virtual void Invoke(int& nValue);
};

struct Delegate_0000000141097880
{
    unsigned long long nStorage;   // the target inline, or a heap pointer tagged with bit 0

    ICallable_0000000141097880* Get(bool bHeap)
    {
        return bHeap ? (ICallable_0000000141097880*)(nStorage & ~1ull) : (ICallable_0000000141097880*)this;
    }
};

struct Owner_0000000141097880
{
    void* pUnk0x00;
    int nValue;                            // 0x08
    char aUnk0x0C[0x2C];
    Delegate_0000000141097880 tDelegate;   // 0x38
};

// 0x0000000141097880
void sub_0000000141097880(Owner_0000000141097880* pThis)
{
    Delegate_0000000141097880* pDelegate = &pThis->tDelegate;
    bool bHeap = (*(unsigned char*)pDelegate & 1) != 0;
    if (pDelegate->Get(bHeap))
    {
        int nValue = pThis->nValue;
        pDelegate->Get(bHeap)->Invoke(nValue);
    }
}

