#include "D2R/Allocator.h"

struct _RTL_CRITICAL_SECTION
{
    char aData[0x28];
};
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

struct Map_14088F1C0;
void sub_000000014088F1C0(Map_14088F1C0* pMap);   // 0x000000014088F1C0

struct Held_14005FCE0
{
    virtual void Destroy(int nFlags);
};
struct Tagged14005F1C0
{
    union
    {
        unsigned long long nValue;          // the held object's address, bit 0 set when it is on the heap
        unsigned char bHeap : 1;
    };
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// A bound function: the held object sits inside, or on the heap when bit 0 is set.
struct Function_141063D80
{
    Tagged14005F1C0 tTagged;                // 0x00
    char aStorage[0x20];                    // 0x08

    __forceinline ~Function_141063D80()
    {
        Held_14005FCE0* pHeld = tTagged.bHeap ? (Held_14005FCE0*)(tTagged.nValue & ~1ull) : (Held_14005FCE0*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
};

struct Map_1410A30D0
{
    char aData[0x50];
    ~Map_1410A30D0();   // 0x00000001410A30D0
};

struct Middleware_1410ACA20
{
    char aData[0x08];
    ~Middleware_1410ACA20();   // 0x00000001410ACA20
};

template <class T>
struct UniquePtr_141063D80
{
    T* p;
    __forceinline ~UniquePtr_141063D80()
    {
        if (p)
            delete p;
    }
};

struct Queue_14088F1C0
{
    char aData[0x20];
    __forceinline ~Queue_14088F1C0() { sub_000000014088F1C0((Map_14088F1C0*)this); }
};

struct Lock_141063D80
{
    _RTL_CRITICAL_SECTION tSection;
    __forceinline ~Lock_141063D80() { DeleteCriticalSection(&tSection); }
};

// A queue with its own lock.
struct Channel_141063D80
{
    unsigned long long nTag;                // 0x00
    Queue_14088F1C0 tQueue;                 // 0x08
    Lock_141063D80 tLock;                   // 0x28
};

struct Impl_141063D80
{
    Channel_141063D80 tChannel0;            // 0x000
    Channel_141063D80 tChannel1;            // 0x050
    Channel_141063D80 tChannel2;            // 0x0A0
    Channel_141063D80 tChannel3;            // 0x0F0
    UniquePtr_141063D80<Map_1410A30D0> pMap;              // 0x140
    UniquePtr_141063D80<Middleware_1410ACA20> pOther;     // 0x148
    char unk0x150[0x08];
    Function_141063D80 tCallback;           // 0x158
};

struct Owner_141063D80
{
    Impl_141063D80* pImpl;

    ~Owner_141063D80();
};

// Destroys and frees the implementation the owner holds.
// 0x0000000141063D80
Owner_141063D80::~Owner_141063D80()
{
    if (pImpl)
        delete pImpl;
}
