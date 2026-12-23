
#include <intrin.h>

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Callable_14112E340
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
struct Function_14112E340
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20;
    ~Function_14112E340()
    {
        Callable_14112E340* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_14112E340*)(nWord & ~1ull) : (Callable_14112E340*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct SharedPtr_14112E340
{
    ~SharedPtr_14112E340()
    {
        RefCount_0000000140847080* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }

    void* pObject;                              // 0x00
    RefCount_0000000140847080* pRefCount;       // 0x08
};

struct Handler_14112E340
{
    Function_14112E340 tCallback;               // 0x00
    SharedPtr_14112E340 tTarget;                // 0x30
};

// Destroys a callback with its shared target: drops the shared reference, then destroys the callable.
// 0x000000014112E340
void sub_000000014112E340(Handler_14112E340* pHandler)
{
    pHandler->~Handler_14112E340();
}
