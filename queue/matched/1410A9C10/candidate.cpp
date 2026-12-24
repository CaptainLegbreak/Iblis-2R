
#include <intrin.h>

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct Callable_1410A9C10
{
    virtual void Destroy(bool bFree) = 0;
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_1410A9C10
{
    unsigned long long nWord;
    unsigned long long nCapture;
    unsigned long long n10, n18, n20;
    ~Function_1410A9C10()
    {
        Callable_1410A9C10* pTarget = ((Tagged14005F1C0*)this)->bHeap ? (Callable_1410A9C10*)(nWord & ~1ull) : (Callable_1410A9C10*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct SharedPtr_1410A9C10
{
    ~SharedPtr_1410A9C10()
    {
        RefCount_00000001407D5F40* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }

    void* pObject;                              // 0x00
    RefCount_00000001407D5F40* pRefCount;       // 0x08
};

struct Handler_1410A9C10
{
    Function_1410A9C10 tCallback;               // 0x00
    SharedPtr_1410A9C10 tTarget;                // 0x30
};

// Destroys a callback with its shared target: drops the shared reference, then destroys the callable.
// 0x00000001410A9C10
void sub_00000001410A9C10(Handler_1410A9C10* pHandler)
{
    pHandler->~Handler_1410A9C10();
}
