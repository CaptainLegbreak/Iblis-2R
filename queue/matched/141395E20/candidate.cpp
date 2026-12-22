#include <intrin.h>

struct RefCount_1401B1C30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

template <class T>
struct SharedPtr_141395E20
{
    T* pObject;                     // 0x00
    RefCount_1401B1C30* pRep;       // 0x08

    ~SharedPtr_141395E20()
    {
        RefCount_1401B1C30* pCount = pRep;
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
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// The object the tagged slot holds, inline or on the heap; slot 0 is its destructor.
struct Held_141395E20
{
    virtual void Destroy(unsigned int nFlags);
};

inline void DestroyHeld(Tagged14005F1C0* pTagged)
{
    Held_141395E20* pHeld = pTagged->bHeap ? (Held_141395E20*)(pTagged->nValue & ~1ull) : (Held_141395E20*)pTagged;
    if (pHeld)
    {
        pHeld->Destroy(0);
        sub_000000014005F1C0(pTagged);
    }
}

struct Owner_141395510;
void sub_0000000141395510(Owner_141395510* pOwner);   // 0x0000000141395510

// The connection the first pointer holds: its completion callback at 0x28.
struct Connection_141395E20
{
    char pad0x00[0x28];
    Tagged14005F1C0 tCallback;              // 0x28
};

extern const char g_00000001418027E8[];   // 0x00000001418027E8
extern const char g_00000001417F8E48[];   // 0x00000001417F8E48

struct Base_141395E20
{
    const void* pVtbl;                      // 0x00

    ~Base_141395E20() { pVtbl = g_00000001417F8E48; }
};

struct Request_141395E20 : Base_141395E20
{
    SharedPtr_141395E20<Connection_141395E20> tConnection;   // 0x08
    SharedPtr_141395E20<void> tSecond;                       // 0x18
    SharedPtr_141395E20<void> tThird;                        // 0x28

    ~Request_141395E20();
};

// Closes the connection and drops its callback, then releases the three shared pointers.
// 0x0000000141395E20
Request_141395E20::~Request_141395E20()
{
    pVtbl = g_00000001418027E8;
    sub_0000000141395510(reinterpret_cast<Owner_141395510*>(tConnection.pObject));
    DestroyHeld(&tConnection.pObject->tCallback);
}
