extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#include <new>
#include <xmmintrin.h>
#include <string.h>

struct Allocator_14021B2E0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_0000000141721F28[];   // 0x0000000141721F28
struct Object_14066E350
{
    Object_14066E350(void* pFirst, void* pSecond);   // 0x000000014066E350
};
// iblis: differs the caller passes the constructor its two arguments, which its body may never read

#pragma pack(push, 4)
struct Base_14021B2E0
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x168 - 0x8];

    Base_14021B2E0(void* pFirst, void* pSecond) { new (this) Object_14066E350(pFirst, pSecond); }
};
// The object's vtable goes in before its members are set.
struct Derived_14021B2E0 : Base_14021B2E0
{
    Derived_14021B2E0(void* pFirst, void* pSecond) : Base_14021B2E0(pFirst, pSecond) { pVtbl = g_0000000141721F28; }
};

struct Object_14021B2E0 : Derived_14021B2E0
{
    void* p168;                             // 0x168
    void* p170;                             // 0x170
    void* p178;                             // 0x178
    int n180;                               // 0x180
    int n184;                               // 0x184
    int n188;                               // 0x188
    int n18C;                               // 0x18C
    int n190;                               // 0x190
    int n194;                               // 0x194
    int n198;                               // 0x198
    int n19C;                               // 0x19C
    int n1A0;                               // 0x1A0
    int n1A4;                               // 0x1A4
    int n1A8;                               // 0x1A8
    int n1AC;                               // 0x1AC
    float f1B0;                             // 0x1B0
    float f1B4;                             // 0x1B4
    int n1B8;                               // 0x1B8
    int n1BC;                               // 0x1BC
    int n1C0;                               // 0x1C0
    bool b1C4;                              // 0x1C4
    bool b1C5;                              // 0x1C5
    bool b1C6;                              // 0x1C6
    char unk0x1C7[1];
    int n1C8;                               // 0x1C8
    bool b1CC;                              // 0x1CC
    char unk0x1CD[3];
    void* p1D0;                             // 0x1D0
    void* a1D8[4];                          // 0x1D8
    void* p1F8;                             // 0x1F8
    int n200;                               // 0x200
    int n204;                               // 0x204
    int n208;                               // 0x208
    int n20C;                               // 0x20C
    int n210;                               // 0x210
    int n214;                               // 0x214
    int n218;                               // 0x218
    int n21C;                               // 0x21C
    int n220;                               // 0x220
    int n224;                               // 0x224
    int n228;                               // 0x228
    int n22C;                               // 0x22C
    int n230;                               // 0x230
    int n234;                               // 0x234
    bool b238;                              // 0x238
    bool b239;                              // 0x239
    char unk0x23A[6];
    void* p240;                             // 0x240
    void* p248;                             // 0x248
    void* p250;                             // 0x250

    Object_14021B2E0(void* pFirst, void* pSecond) : Derived_14021B2E0(pFirst, pSecond)
    {
        const __m128 tZero = _mm_setzero_ps();
        p168 = 0;
        p170 = 0;
        n1AC = 0;
        // not original: keeps the constant stores below behind the vtable store, where the original has them
        _ReadWriteBarrier();
        f1B0 = 1.0f;
        f1B4 = 1.0f;
        n1B8 = 0;
        n1BC = 0;
        n1C0 = -1;
        b1C4 = false;
        b1C5 = true;
        b1C6 = false;
        n1C8 = 0;
        b1CC = false;
        n180 = 0;
        n184 = 12;
        n188 = 255;
        n18C = 255;
        n190 = 255;
        n194 = 255;
        n198 = 255;
        n19C = 255;
        n1A0 = 255;
        n1A4 = 255;
        n1A8 = 0;
        *(void* volatile*)&p178 = 0;
        _mm_storeu_ps((float*)&a1D8[0], tZero);
        _mm_storeu_ps((float*)&a1D8[2], tZero);
        p1D0 = 0;
        p1F8 = 0;
        n200 = 0;
        n204 = 200; n208 = 0; n20C = 0; n210 = 0; n214 = 255; n218 = 0; n21C = 0; n220 = 0;
        // not original: written as volatile, it ends the group of zero stores where the original does
        *(volatile long long*)&n224 = 0;
        n22C = 0; n230 = 0;
        n234 = 0;
        b238 = false; b239 = false;
        p240 = 0;
        p248 = 0;
        p250 = 0;
    }
};
#pragma pack(pop)

// Allocates the 0x258-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x000000014021B2E0
Object_14021B2E0* sub_000000014021B2E0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_14021B2E0*>((char*)&g_0000000141A87F18)->Alloc(0x258, 4);
    return pMemory ? new (pMemory) Object_14021B2E0(pFirst, pSecond) : nullptr;
}
