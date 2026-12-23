extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#include <new>
#include <xmmintrin.h>
#include <string.h>

struct Allocator_1406B37A0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_0000000141744AE0[];   // 0x0000000141744AE0
void* sub_0000000140666EE0(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140666EE0
// iblis: differs the caller passes the constructor its two arguments, which its body may never read

#pragma pack(push, 4)
struct Base_1406B37A0
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x88 - 0x8];

    Base_1406B37A0(void* pFirst, void* pSecond) { sub_0000000140666EE0(this, pFirst, pSecond); }
};
// The object's vtable goes in before its members are set.
struct Derived_1406B37A0 : Base_1406B37A0
{
    Derived_1406B37A0(void* pFirst, void* pSecond) : Base_1406B37A0(pFirst, pSecond) { pVtbl = g_0000000141744AE0; }
};

struct Object_1406B37A0 : Derived_1406B37A0
{
    int n088;                               // 0x088
    int n08C;                               // 0x08C
    int n090;                               // 0x090
    int n094;                               // 0x094
    int n098;                               // 0x098
    int n09C;                               // 0x09C
    int n0A0;                               // 0x0A0
    int n0A4;                               // 0x0A4
    int n0A8;                               // 0x0A8
    int n0AC;                               // 0x0AC
    int n0B0;                               // 0x0B0
    int n0B4;                               // 0x0B4
    float f0B8;                             // 0x0B8
    float f0BC;                             // 0x0BC
    int n0C0;                               // 0x0C0
    int n0C4;                               // 0x0C4
    int n0C8;                               // 0x0C8
    bool b0CC;                              // 0x0CC
    bool b0CD;                              // 0x0CD
    bool b0CE;                              // 0x0CE
    char unk0x0CF[1];
    int n0D0;                               // 0x0D0
    bool b0D4;                              // 0x0D4
    char unk0x0D5[3];
    void* p0D8;                             // 0x0D8
    void* a0E0[4];                          // 0x0E0
    void* p100;                             // 0x100
    int n108;                               // 0x108
    int n10C;                               // 0x10C
    int n110;                               // 0x110
    int n114;                               // 0x114
    int n118;                               // 0x118
    int n11C;                               // 0x11C
    int n120;                               // 0x120
    int n124;                               // 0x124

    Object_1406B37A0(void* pFirst, void* pSecond) : Derived_1406B37A0(pFirst, pSecond)
    {
        const __m128 tZero = _mm_setzero_ps();
        n0B4 = 0;
        // not original: keeps the constant stores below behind the vtable store, where the original has them
        _ReadWriteBarrier();
        f0B8 = 1.0f;
        f0BC = 1.0f;
        n0C0 = 0;
        n0C4 = 0;
        n0C8 = -1;
        b0CC = false;
        b0CD = true;
        b0CE = false;
        n0D0 = 0;
        b0D4 = false;
        n088 = 0;
        n08C = 12;
        n090 = 255;
        n094 = 255;
        n098 = 255;
        n09C = 255;
        n0A0 = 255;
        n0A4 = 255;
        n0A8 = 255;
        n0AC = 255;
        n0B0 = 0;
        _mm_storeu_ps((float*)&a0E0[0], tZero);
        _mm_storeu_ps((float*)&a0E0[2], tZero);
        p0D8 = 0;
        p100 = 0;
        n108 = 0;
        n10C = 200;
        n110 = 0;
        n114 = 0;
        n118 = 0;
        n11C = 255;
        n120 = 0;
        n124 = 0;
    }
};
#pragma pack(pop)

// Allocates the 0x128-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x00000001406B37A0
Object_1406B37A0* sub_00000001406B37A0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_1406B37A0*>((char*)&g_0000000141A87F18)->Alloc(0x128, 4);
    return pMemory ? new (pMemory) Object_1406B37A0(pFirst, pSecond) : nullptr;
}
