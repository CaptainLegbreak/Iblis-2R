union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Callable_14106A740
{
    virtual void* Destroy(unsigned int nFlags);
    virtual void Invoke();
};

// blz::function<void()>: bit 0 set means that the slot holds a heap pointer (1 alone is empty); clear means that the
// object lives in the slot itself.
struct Function_14106A740
{
    Tagged14005F1C0 tSlot;

    __forceinline Callable_14106A740* Get()
    {
        return tSlot.bHeap ? (Callable_14106A740*)(tSlot.nValue & ~1ull) : (Callable_14106A740*)this;
    }
    __forceinline void Reset()
    {
        Callable_14106A740* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70(&tSlot);
        }
    }
    __forceinline ~Function_14106A740() { Reset(); }
};

// Runs a function once, at the end of a scope.
struct ScopeExit_14106A740
{
    Function_14106A740 tFunction;                   // 0x00

    ~ScopeExit_14106A740();   // 0x000000014106A740
};

// 0x000000014106A740
ScopeExit_14106A740::~ScopeExit_14106A740()
{
    if (tFunction.Get())
    {
        tFunction.Get()->Invoke();
        tFunction.Reset();
    }

}
