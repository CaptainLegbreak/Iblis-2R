// Invokes the owner's delegate with a copy of the value, if the delegate is bound.
struct ICallable_0000000141125280
{
    virtual void Slot0();
    virtual void Invoke(int& nValue);
};

struct Delegate_0000000141125280
{
    unsigned long long nStorage;   // the target inline, or a heap pointer tagged with bit 0

    ICallable_0000000141125280* Get(bool bHeap)
    {
        return bHeap ? (ICallable_0000000141125280*)(nStorage & ~1ull) : (ICallable_0000000141125280*)this;
    }
};

struct Owner_0000000141125280
{
    char aUnk0x00[0x28];
    Delegate_0000000141125280 tDelegate;   // 0x28
};

// 0x0000000141125280
void sub_0000000141125280(Owner_0000000141125280* pThis, const int* pValue)
{
    Delegate_0000000141125280* pDelegate = &pThis->tDelegate;
    bool bHeap = (*(unsigned char*)pDelegate & 1) != 0;
    if (pDelegate->Get(bHeap))
    {
        int nValue = *pValue;
        pDelegate->Get(bHeap)->Invoke(nValue);
    }
}
