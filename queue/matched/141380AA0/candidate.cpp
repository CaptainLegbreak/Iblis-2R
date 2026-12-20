// Destructor: destroys the held callback, then drops the two shared references.
#include <intrin.h>

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// The object a tagged slot holds, inline in the slot or on the heap.
struct Held_141380AA0
{
    virtual void Destroy(unsigned int nFlags);
};

struct Callback_141380AA0
{
    Tagged14005F1C0 tTagged;                // 0x00

    __forceinline ~Callback_141380AA0()
    {
        Held_141380AA0* pHeld = tTagged.bHeap ? (Held_141380AA0*)(tTagged.nValue & ~1ull) : (Held_141380AA0*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};

class RefCount_141380AA0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedRef_141380AA0
{
    void* pObject;                          // 0x00
    RefCount_141380AA0* pRefCount;          // 0x08

    __forceinline ~SharedRef_141380AA0()
    {
        RefCount_141380AA0* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

struct Object_141380AA0
{
    SharedRef_141380AA0 tFirst;             // 0x00
    SharedRef_141380AA0 tSecond;            // 0x10
    Callback_141380AA0 tCallback;           // 0x20

    ~Object_141380AA0();
};

// 0x0000000141380AA0
Object_141380AA0::~Object_141380AA0()
{
}
