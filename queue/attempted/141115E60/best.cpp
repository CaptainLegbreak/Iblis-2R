#include <xmmintrin.h>
#include <new>
union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005F1C0(Tagged14005F1C0*);   // 0x000000014005F1C0
extern void* g_00000001417BF6A0[];   // 0x00000001417BF6A0
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);


// The list the callback fills, returned by value.
struct List_1115E60
{
    void* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    List_1115E60() : pData(nullptr), nSize(0), nCapacity(0) {}
};

struct Owner_1115E60
{
    char pad[0x390];
    void* queue;                        // 0x390
    void* lock;                         // 0x398
    List_1115E60 Collect();
};

struct Capture_1115E60
{
    Owner_1115E60* owner;
    List_1115E60* result;
    Capture_1115E60(Owner_1115E60* p, List_1115E60* r) : owner(p), result(r) {}
    Capture_1115E60(const Capture_1115E60& other)
    {
        _mm_storeu_ps((float*)this, _mm_load_ps((const float*)&other));
    }
};
struct Callable_1115E60 { void** vptr; char capture[32]; };
using Invoke_1115E60 = void (*)(void*, void*);
using Destroy_1115E60 = void (*)(void*, int);
inline void* Target_1115E60(Callable_1115E60* p) { return (*(unsigned char*)p & 1) ? (void*)(*(unsigned long long*)p & ~1ull) : p; }
// Non-original explicit tagged-callable model, as in the verified sibling 0x141115D70; this capture is the owner and the list.

// Collects the queue's entries into a new list under the owner's lock.
// 0x0000000141115E60
List_1115E60 Owner_1115E60::Collect()
{
    Owner_1115E60* p = this;
    List_1115E60 result;
    alignas(16) Capture_1115E60 capture{ p, &result };
    Callable_1115E60 callable;
    new (callable.capture) Capture_1115E60(static_cast<const Capture_1115E60&>(capture));
    callable.vptr = g_00000001417BF6A0;
    AcquireSRWLockExclusive(&p->lock);
    auto target = Target_1115E60(&callable);
    reinterpret_cast<Invoke_1115E60>((*reinterpret_cast<void***>(target))[1])(target, p->queue);
    ReleaseSRWLockExclusive(&p->lock);
    target = Target_1115E60(&callable);
    if (target)
    {
        reinterpret_cast<Destroy_1115E60>((*reinterpret_cast<void***>(target))[0])(target, 0);
        sub_000000014005F1C0((Tagged14005F1C0*)&callable);
    }
    return result;
}
