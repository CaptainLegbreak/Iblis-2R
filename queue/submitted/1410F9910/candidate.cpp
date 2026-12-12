// Invokes the owner's delegate with a copy of the value, if the delegate is bound.
struct ICallable_00000001410F9910
{
    virtual void Slot0();
    virtual void Invoke(int& nValue);
};

struct Delegate_00000001410F9910
{
    unsigned long long nStorage;   // the target inline, or a heap pointer tagged with bit 0

    ICallable_00000001410F9910* Get(bool bHeap)
    {
        return bHeap ? (ICallable_00000001410F9910*)(nStorage & ~1ull) : (ICallable_00000001410F9910*)this;
    }
};

struct Owner_00000001410F9910
{
    char aUnk0x00[0x48];
    Delegate_00000001410F9910 tDelegate;   // 0x48
};

// 0x00000001410F9910
void sub_00000001410F9910(Owner_00000001410F9910* pThis, const int* pValue)
{
    Delegate_00000001410F9910* pDelegate = &pThis->tDelegate;
    bool bHeap = (*(unsigned char*)pDelegate & 1) != 0;
    if (pDelegate->Get(bHeap))
    {
        int nValue = *pValue;
        pDelegate->Get(bHeap)->Invoke(nValue);
    }
}
