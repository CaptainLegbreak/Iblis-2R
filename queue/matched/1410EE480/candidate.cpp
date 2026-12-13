// Invokes the owner's delegate with a copy of the value, if the delegate is bound.
struct ICallable_00000001410EE480
{
    virtual void Slot0();
    virtual void Invoke(int& nValue);
};

struct Delegate_00000001410EE480
{
    unsigned long long nStorage;   // the target inline, or a heap pointer tagged with bit 0

    ICallable_00000001410EE480* Get(bool bHeap)
    {
        return bHeap ? (ICallable_00000001410EE480*)(nStorage & ~1ull) : (ICallable_00000001410EE480*)this;
    }
};

struct Owner_00000001410EE480
{
    char aUnk0x00[0x8];
    Delegate_00000001410EE480 tDelegate;   // 0x8
};

// 0x00000001410EE480
void sub_00000001410EE480(Owner_00000001410EE480* pThis, const int* pValue)
{
    Delegate_00000001410EE480* pDelegate = &pThis->tDelegate;
    bool bHeap = (*(unsigned char*)pDelegate & 1) != 0;
    if (pDelegate->Get(bHeap))
    {
        int nValue = *pValue;
        pDelegate->Get(bHeap)->Invoke(nValue);
    }
}
