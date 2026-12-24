#include <string.h>
[[nodiscard]] inline void* __cdecl operator new[](size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }
struct Allocator_140161020
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* const g_0000000141631F78[];   // 0x0000000141631F78
struct Object_1405FEA10
{
    Object_1405FEA10(void* pFirst, void* pSecond);   // 0x00000001405FEA10
    // iblis: differs this caller still passes its two arguments in rdx and r8; the base constructor itself takes only this
};

struct Slot_140154ED0
{
    char aData[0x28];

    Slot_140154ED0();   // 0x000000014005EDF0
};

struct Block_140154ED0
{
    int aValues[16];
};
struct Table_140154ED0
{
    unsigned long long n00;                 // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    float fLoad;                            // 0x18
    Table_140154ED0() : n00(8)
    {
        p10 = 0;
        p08 = 0;
        fLoad = 1.0f;
    }
};
struct Object_140154ED0
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x168 - 0x8];
    Block_140154ED0 tBlock;           // 0x168
    int n1A8;                               // 0x1A8
    int n1AC;                               // 0x1AC
    Slot_140154ED0 aSlots[16];              // 0x1B0
    void* p430;                      // 0x430
    int n438;                        // 0x438
    void* p440;                      // 0x440
    void* p448;                      // 0x448
    void* p450;                      // 0x450
    Table_140154ED0 tFirst;                 // 0x458
    Table_140154ED0 tSecond;                // 0x478
};
inline Object_140154ED0* Construct_140154ED0(Object_140154ED0* pThis, void* pFirst, void* pSecond)
{
    new (static_cast<void*>(pThis)) Object_1405FEA10(pFirst, pSecond);
    pThis->pVtbl = (const char*)g_0000000141631F78;
    memset(&pThis->tBlock, 0, sizeof(pThis->tBlock));
    pThis->n1A8 = 0;
    new (pThis->aSlots) Slot_140154ED0[16];
    pThis->p430 = 0;
    pThis->n438 = 0;
    pThis->p440 = 0;
    pThis->p448 = 0;
    pThis->p450 = 0;
    new (&pThis->tFirst) Table_140154ED0;
    new (&pThis->tSecond) Table_140154ED0;
    return pThis;
}
// Allocates the 0x498-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x0000000140154ED0
Object_140154ED0* sub_0000000140154ED0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140161020*>((char*)&g_0000000141998D18)->Alloc(0x498, 4);
    return pMemory ? Construct_140154ED0((Object_140154ED0*)pMemory, pFirst, pSecond) : 0;
}
