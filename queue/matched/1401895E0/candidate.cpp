#include <string.h>
[[nodiscard]] inline void* __cdecl operator new[](size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }
struct Allocator_14019C350
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* const g_000000014171E080[];   // 0x000000014171E080
struct Object_14066E350
{
    Object_14066E350(void* pFirst, void* pSecond);   // 0x000000014066E350
    // iblis: differs this caller still passes its two arguments in rdx and r8; the base constructor itself takes only this
};

struct Slot_1401895E0
{
    char aData[0x28];

    Slot_1401895E0();   // 0x000000014005EF60
};

struct Block_1401895E0
{
    int aValues[16];
};
struct Table_1401895E0
{
    unsigned long long n00;                 // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    float fLoad;                            // 0x18
    Table_1401895E0() : n00(8)
    {
        p10 = 0;
        p08 = 0;
        fLoad = 1.0f;
    }
};
struct Object_1401895E0
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x168 - 0x8];
    Block_1401895E0 tBlock;           // 0x168
    int n1A8;                               // 0x1A8
    int n1AC;                               // 0x1AC
    Slot_1401895E0 aSlots[16];              // 0x1B0
    void* p430;                      // 0x430
    int n438;                        // 0x438
    void* p440;                      // 0x440
    void* p448;                      // 0x448
    void* p450;                      // 0x450
    Table_1401895E0 tFirst;                 // 0x458
    Table_1401895E0 tSecond;                // 0x478
};
inline Object_1401895E0* Construct_1401895E0(Object_1401895E0* pThis, void* pFirst, void* pSecond)
{
    new (static_cast<void*>(pThis)) Object_14066E350(pFirst, pSecond);
    pThis->pVtbl = (const char*)g_000000014171E080;
    memset(&pThis->tBlock, 0, sizeof(pThis->tBlock));
    pThis->n1A8 = 0;
    new (pThis->aSlots) Slot_1401895E0[16];
    pThis->p430 = 0;
    pThis->n438 = 0;
    pThis->p440 = 0;
    pThis->p448 = 0;
    pThis->p450 = 0;
    new (&pThis->tFirst) Table_1401895E0;
    new (&pThis->tSecond) Table_1401895E0;
    return pThis;
}
// Allocates the 0x498-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x00000001401895E0
Object_1401895E0* sub_00000001401895E0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_14019C350*>((char*)&g_0000000141A87F18)->Alloc(0x498, 4);
    return pMemory ? Construct_1401895E0((Object_1401895E0*)pMemory, pFirst, pSecond) : 0;
}
