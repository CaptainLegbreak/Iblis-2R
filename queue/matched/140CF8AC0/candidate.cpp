extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#include <new>

struct Allocator_140CF8AC0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned int nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_00000001417999F0[];   // 0x00000001417999F0
void* sub_00000001401F2220(void* pThis, void* pFirst, void* pSecond);   // 0x00000001401F2220
// iblis: differs this unit's own view of the types; same registers and sizes

struct Base_140CF8AC0
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x158 - 0x8];

    Base_140CF8AC0(void* pFirst, void* pSecond) { sub_00000001401F2220(this, pFirst, pSecond); }
};
struct Object_140CF8AC0 : Base_140CF8AC0
{
    float f158;                             // 0x158
    float f15C;                             // 0x15C
    float f160;                             // 0x160
    float f164;                             // 0x164
    float f168;                             // 0x168
    float f16C;                             // 0x16C
    float f170;                             // 0x170
    float f174;                             // 0x174
    long long n178;                         // 0x178
    long long n180;                         // 0x180
    float f188;                             // 0x188
    float f18C;                             // 0x18C
    long long n190;                         // 0x190
    long long n198;                         // 0x198
    char unk0x1A0[0x1D8 - 0x1A0];
    long long n1D8;                         // 0x1D8
    bool b1E0;                              // 0x1E0
    long long n1E8;                         // 0x1E8
    char unk0x1F0[0x8];

    Object_140CF8AC0(void* pFirst, void* pSecond)
        : Base_140CF8AC0(pFirst, pSecond), f158(1.0f)
    {
        pVtbl = g_00000001417999F0;
        n178 = 0;
        n180 = 0;
        f15C = 1.0f;
        f160 = 0.95f;
        f164 = 0.75f;
        f168 = 0.3f;
        f16C = 0.0f;
        f170 = 1.0f;
        f174 = 0.0f;
        f188 = 1.0f;
        f18C = 0.0f;
        _ReadWriteBarrier();   // non-original: keeps the stores around it apart
        n198 = 0;
        n1D8 = 0;
        b1E0 = false;
        n1E8 = 0;
        n190 = -1;
    }
};

// Creates the object from the UI allocator with its default factors.
// 0x0000000140CF8AC0
Object_140CF8AC0* sub_0000000140CF8AC0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = ((Allocator_140CF8AC0*)((char*)&g_0000000141A87F18))->Allocate(0x1F8, 4);
    return pMemory ? new (pMemory) Object_140CF8AC0(pFirst, pSecond) : nullptr;
}
