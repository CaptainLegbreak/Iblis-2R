// Invokes the owner's delegate with a copy of the value, if the delegate is bound.
struct ICallable_000000014106A1A0
{
    virtual void Slot0();
    virtual void Invoke(int& nValue);
};

struct Delegate_000000014106A1A0
{
    unsigned long long nStorage;   // the target inline, or a heap pointer tagged with bit 0

    ICallable_000000014106A1A0* Get(bool bHeap)
    {
        return bHeap ? (ICallable_000000014106A1A0*)(nStorage & ~1ull) : (ICallable_000000014106A1A0*)this;
    }
};

struct Owner_000000014106A1A0
{
    char aUnk0x00[0x8];
    Delegate_000000014106A1A0 tDelegate;   // 0x8
};

// 0x000000014106A1A0
void sub_000000014106A1A0(Owner_000000014106A1A0* pThis, const int* pValue)
{
    Delegate_000000014106A1A0* pDelegate = &pThis->tDelegate;
    bool bHeap = (*(unsigned char*)pDelegate & 1) != 0;
    if (pDelegate->Get(bHeap))
    {
        int nValue = *pValue;
        pDelegate->Get(bHeap)->Invoke(nValue);
    }
}
