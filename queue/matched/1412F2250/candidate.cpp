// Destructor: destroys the held callback, then drops the two shared references.
#include <intrin.h>

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// The object a tagged slot holds, inline in the slot or on the heap.
struct Held_1412F2250
{
    virtual void Destroy(unsigned int nFlags);
};

struct Callback_1412F2250
{
    Tagged14005F1C0 tTagged;                // 0x00

    __forceinline ~Callback_1412F2250()
    {
        Held_1412F2250* pHeld = tTagged.bHeap ? (Held_1412F2250*)(tTagged.nValue & ~1ull) : (Held_1412F2250*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
};

class RefCount_1412F2250
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedRef_1412F2250
{
    void* pObject;                          // 0x00
    RefCount_1412F2250* pRefCount;          // 0x08

    __forceinline ~SharedRef_1412F2250()
    {
        RefCount_1412F2250* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }
};

struct Object_1412F2250
{
    SharedRef_1412F2250 tFirst;             // 0x00
    SharedRef_1412F2250 tSecond;            // 0x10
    Callback_1412F2250 tCallback;           // 0x20

    ~Object_1412F2250();
};

// 0x00000001412F2250
Object_1412F2250::~Object_1412F2250()
{
}
