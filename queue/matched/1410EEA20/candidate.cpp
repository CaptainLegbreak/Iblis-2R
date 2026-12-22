union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Callable_1410EEA20
{
    virtual void* Destroy(unsigned int nFlags);
    virtual void Invoke();
};

// blz::function<void()>: bit 0 set means that the slot holds a heap pointer (1 alone is empty); clear means that the
// object lives in the slot itself.
struct Function_1410EEA20
{
    Tagged14005F1C0 tSlot;

    __forceinline Callable_1410EEA20* Get()
    {
        return tSlot.bHeap ? (Callable_1410EEA20*)(tSlot.nValue & ~1ull) : (Callable_1410EEA20*)this;
    }
    __forceinline void Reset()
    {
        Callable_1410EEA20* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0(&tSlot);
        }
    }
    __forceinline ~Function_1410EEA20() { Reset(); }
};

// Runs a function once, at the end of a scope.
struct ScopeExit_1410EEA20
{
    Function_1410EEA20 tFunction;                   // 0x00

    ~ScopeExit_1410EEA20();   // 0x00000001410EEA20
};

// 0x00000001410EEA20
ScopeExit_1410EEA20::~ScopeExit_1410EEA20()
{
    if (tFunction.Get())
    {
        tFunction.Get()->Invoke();
        tFunction.Reset();
    }

}
