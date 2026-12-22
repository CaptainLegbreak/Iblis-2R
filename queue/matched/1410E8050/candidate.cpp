#include "D2R/Allocator.h"

struct _RTL_CRITICAL_SECTION
{
    char aData[0x28];
};
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

struct Map_140900760;
void sub_0000000140900760(Map_140900760* pMap);   // 0x0000000140900760

struct Held_140064BE0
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
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// A bound function: the held object sits inside, or on the heap when bit 0 is set.
struct Function_1410E8050
{
    Tagged14005F1C0 tTagged;                // 0x00
    char aStorage[0x20];                    // 0x08

    __forceinline ~Function_1410E8050()
    {
        Held_140064BE0* pHeld = tTagged.bHeap ? (Held_140064BE0*)(tTagged.nValue & ~1ull) : (Held_140064BE0*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};

struct Map_141127800
{
    char aData[0x50];
    ~Map_141127800();   // 0x0000000141127800
};

struct Middleware_1411310B0
{
    char aData[0x08];
    ~Middleware_1411310B0();   // 0x00000001411310B0
};

template <class T>
struct UniquePtr_1410E8050
{
    T* p;
    __forceinline ~UniquePtr_1410E8050()
    {
        if (p)
            delete p;
    }
};

struct Queue_140900760
{
    char aData[0x20];
    __forceinline ~Queue_140900760() { sub_0000000140900760((Map_140900760*)this); }
};

struct Lock_1410E8050
{
    _RTL_CRITICAL_SECTION tSection;
    __forceinline ~Lock_1410E8050() { DeleteCriticalSection(&tSection); }
};

// A queue with its own lock.
struct Channel_1410E8050
{
    unsigned long long nTag;                // 0x00
    Queue_140900760 tQueue;                 // 0x08
    Lock_1410E8050 tLock;                   // 0x28
};

struct Impl_1410E8050
{
    Channel_1410E8050 tChannel0;            // 0x000
    Channel_1410E8050 tChannel1;            // 0x050
    Channel_1410E8050 tChannel2;            // 0x0A0
    Channel_1410E8050 tChannel3;            // 0x0F0
    UniquePtr_1410E8050<Map_141127800> pMap;              // 0x140
    UniquePtr_1410E8050<Middleware_1411310B0> pOther;     // 0x148
    char unk0x150[0x08];
    Function_1410E8050 tCallback;           // 0x158
};

struct Owner_1410E8050
{
    Impl_1410E8050* pImpl;

    ~Owner_1410E8050();
};

// Destroys and frees the implementation the owner holds.
// 0x00000001410E8050
Owner_1410E8050::~Owner_1410E8050()
{
    if (pImpl)
        delete pImpl;
}
