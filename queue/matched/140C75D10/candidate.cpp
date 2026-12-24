extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#include <new>

struct Allocator_140C75D10
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned int nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_00000001416AC2C0[];   // 0x00000001416AC2C0
void* sub_00000001401AFB00(void* pThis, void* pFirst, void* pSecond);   // 0x00000001401AFB00
// iblis: differs this unit's own view of the types; same registers and sizes

struct Base_140C75D10
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x158 - 0x8];

    Base_140C75D10(void* pFirst, void* pSecond) { sub_00000001401AFB00(this, pFirst, pSecond); }
};
struct Object_140C75D10 : Base_140C75D10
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

    Object_140C75D10(void* pFirst, void* pSecond)
        : Base_140C75D10(pFirst, pSecond), f158(1.0f)
    {
        pVtbl = g_00000001416AC2C0;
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
// 0x0000000140C75D10
Object_140C75D10* sub_0000000140C75D10(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = ((Allocator_140C75D10*)((char*)&g_0000000141998D18))->Allocate(0x1F8, 4);
    return pMemory ? new (pMemory) Object_140C75D10(pFirst, pSecond) : nullptr;
}
