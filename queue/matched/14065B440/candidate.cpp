#include <new>
#include <xmmintrin.h>
#include <string.h>

struct Allocator_14065B440
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_000000014173D6F8[];   // 0x000000014173D6F8
void* Object_14066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350
// iblis: differs the caller passes the constructor its two arguments, which its body may never read

#pragma pack(push, 4)
struct Base_14065B440
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x168 - 0x8];

    Base_14065B440(void* pFirst, void* pSecond) { Object_14066E350(this, pFirst, pSecond); }
};
// The object's vtable goes in before its members are set.
struct Derived_14065B440 : Base_14065B440
{
    Derived_14065B440(void* pFirst, void* pSecond) : Base_14065B440(pFirst, pSecond) { pVtbl = g_000000014173D6F8; }
};

struct String_14065B440
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    __forceinline void Init()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000F;
        pData[0] = 0;
    }
};
struct Object_14065B440 : Derived_14065B440
{
    String_14065B440 tText;                 // 0x168
    int n190;                               // 0x190
    int n194;                               // 0x194
    int n198;                               // 0x198
    int n19C;                               // 0x19C
    int n1A0;                               // 0x1A0
    int n1A4;                               // 0x1A4
    int n1A8;                               // 0x1A8
    int n1AC;                               // 0x1AC
    int n1B0;                               // 0x1B0
    int n1B4;                               // 0x1B4
    int n1B8;                               // 0x1B8
    int n1BC;                               // 0x1BC
    float f1C0;                             // 0x1C0
    float f1C4;                             // 0x1C4
    int n1C8;                               // 0x1C8
    int n1CC;                               // 0x1CC
    int n1D0;                               // 0x1D0
    bool b1D4;                              // 0x1D4
    bool b1D5;                              // 0x1D5
    bool b1D6;                              // 0x1D6
    char unk0x1D7[1];
    int n1D8;                               // 0x1D8
    bool b1DC;                              // 0x1DC
    char unk0x1DD[3];
    void* p1E0;                             // 0x1E0
    void* a1E8[4];                          // 0x1E8
    void* p208;                             // 0x208
    int n210;                               // 0x210
    int n214;                               // 0x214
    int n218;                               // 0x218
    int n21C;                               // 0x21C
    int n220;                               // 0x220
    int n224;                               // 0x224
    int n228;                               // 0x228
    int n22C;                               // 0x22C

    Object_14065B440(void* pFirst, void* pSecond) : Derived_14065B440(pFirst, pSecond)
    {
        const __m128 tZero = _mm_setzero_ps();
        tText.Init();
        n1BC = 0;
        f1C0 = 1.0f;
        f1C4 = 1.0f;
        n1C8 = 0;
        n1CC = 0;
        n1D0 = -1;
        b1D4 = false;
        b1D5 = true;
        b1D6 = false;
        n1D8 = 0;
        b1DC = false;
        n190 = 0;
        n194 = 12;
        n198 = 255;
        n19C = 255;
        n1A0 = 255;
        n1A4 = 255;
        n1A8 = 255;
        n1AC = 255;
        n1B0 = 255;
        n1B4 = 255;
        n1B8 = 0;
        _mm_storeu_ps((float*)&a1E8[0], tZero);
        _mm_storeu_ps((float*)&a1E8[2], tZero);
        p1E0 = 0;
        p208 = 0;
        n210 = 0;
        n214 = 200;
        n218 = 0;
        n21C = 0;
        n220 = 0;
        n224 = 255;
        n228 = 0;
        n22C = 0;
    }
};
#pragma pack(pop)

// Allocates the 0x230-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x000000014065B440
Object_14065B440* sub_000000014065B440(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_14065B440*>((char*)&g_0000000141A87F18)->Alloc(0x230, 4);
    return pMemory ? new (pMemory) Object_14065B440(pFirst, pSecond) : nullptr;
}
