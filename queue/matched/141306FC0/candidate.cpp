#include <intrin.h>

struct RefCount_1401742E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

template <class T>
struct SharedPtr_141306FC0
{
    T* pObject;                     // 0x00
    RefCount_1401742E0* pRep;       // 0x08

    ~SharedPtr_141306FC0()
    {
        RefCount_1401742E0* pCount = pRep;
        if (pCount)
        {
            if (_InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
            {
                pCount->Destroy();
                long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
                if (nWeaks - 1 == 0)
                    pCount->DeleteThis();
            }
        }
    }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// The object the tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct Held_141306FC0
{
    virtual void Destroy(unsigned int nFlags);
};

inline void DestroyHeld(Tagged14005F1C0* pTagged)
{
    Held_141306FC0* pHeld = pTagged->bHeap ? (Held_141306FC0*)(pTagged->nValue & ~1ull) : (Held_141306FC0*)pTagged;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005EF70(pTagged);
    }
}

struct Owner_1413066B0;
void sub_00000001413066B0(Owner_1413066B0* pOwner);   // 0x00000001413066B0

// The connection the first pointer holds: its completion callback at 0x28.
struct Connection_141306FC0
{
    char pad0x00[0x28];
    Tagged14005F1C0 tCallback;              // 0x28
};

extern const char g_0000000141715868[];   // 0x0000000141715868
extern const char g_000000014170B800[];   // 0x000000014170B800

struct Base_141306FC0
{
    const void* pVtbl;                      // 0x00

    ~Base_141306FC0() { pVtbl = g_000000014170B800; }
};

struct Request_141306FC0 : Base_141306FC0
{
    SharedPtr_141306FC0<Connection_141306FC0> tConnection;   // 0x08
    SharedPtr_141306FC0<void> tSecond;                       // 0x18
    SharedPtr_141306FC0<void> tThird;                        // 0x28

    ~Request_141306FC0();
};

// Closes the connection and drops its callback, then releases the three shared pointers.
// 0x0000000141306FC0
Request_141306FC0::~Request_141306FC0()
{
    pVtbl = g_0000000141715868;
    sub_00000001413066B0(reinterpret_cast<Owner_1413066B0*>(tConnection.pObject));
    DestroyHeld(&tConnection.pObject->tCallback);
}
