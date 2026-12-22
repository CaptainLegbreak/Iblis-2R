extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

class RefCount_141392020
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Callable_141392020
{
    virtual void Destroy(bool bFree) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_141392020
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20;
    ~Function_141392020()
    {
        Callable_141392020* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_141392020*)(nWord & ~1ull) : (Callable_141392020*)this;
        if (pTarget)
        {
    // Non-original, no code: one more use, which settles the order in which the registers are given out.
    if (nWord) { _ReadWriteBarrier(); }

            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct SharedPtr_141392020
{
    ~SharedPtr_141392020()
    {
        RefCount_141392020* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }

    void* pObject;                              // 0x00
    RefCount_141392020* pRefCount;       // 0x08
};

struct Table_14084BAD0;
void sub_000000014084BAD0(Table_14084BAD0* pMember);   // 0x000000014084BAD0

struct Value_141392020
{
    Function_141392020 tCallback;               // 0x00
    SharedPtr_141392020 tTarget;                // 0x28
    char tMember[0x10];                         // 0x38
    ~Value_141392020()
    {
        sub_000000014084BAD0(reinterpret_cast<Table_14084BAD0*>(tMember));
    }
};

// A make_shared control block holding the value in place.
struct RefCountObj_141392020
{
    void* pVtbl;                                // 0x00
    long nUses;                                 // 0x08
    long nWeaks;                                // 0x0C
    Value_141392020 tValue;                     // 0x10
};

// The control block's destroy: runs the held value's destructor in place.
// 0x0000000141392020
void sub_0000000141392020(RefCountObj_141392020* pThis)
{
    pThis->tValue.~Value_141392020();
}
