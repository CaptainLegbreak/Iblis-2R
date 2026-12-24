typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new[](size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

struct Allocator_140161020
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_00000001416ABD30[];   // 0x00000001416ABD30
void* Object_1405FEA10(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405FEA10
// iblis: differs the constructor, called here as a function that gives the object back

struct Slot_140C70630
{
    char aData[0x28];

    Slot_140C70630();   // 0x000000014005EDF0
};

struct Object_140C70630
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x8C - 0x8];
    bool b8C;                               // 0x08C
    char unk0x08D[0x168 - 0x8D];
    void* p168;                             // 0x168
    bool b170;                              // 0x170
    char unk0x171[0x178 - 0x171];
    Slot_140C70630 aSlots[15];              // 0x178
    void* p3D0;                             // 0x3D0
    void* p3D8;                             // 0x3D8
    void* p3E0;                             // 0x3E0
    void* p3E8;                             // 0x3E8
    void* p3F0;                             // 0x3F0
    bool b3F8;                              // 0x3F8
    int n3FC;                               // 0x3FC
};

inline Object_140C70630* Construct_140C70630(Object_140C70630* pThis, void* pFirst, void* pSecond)
{
    Object_1405FEA10(pThis, pFirst, pSecond);
    pThis->pVtbl = g_00000001416ABD30;
    pThis->p168 = 0;
    pThis->b170 = false;
    new (pThis->aSlots) Slot_140C70630[15];
    pThis->p3D0 = 0;
    pThis->p3D8 = 0;
    pThis->p3E0 = 0;
    pThis->p3E8 = 0;
    pThis->p3F0 = 0;
    pThis->b3F8 = false;
    pThis->n3FC = 2;
    pThis->b8C = true;
    return pThis;
}

// Allocates the 0x400-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members (its 15 slots built by 0x14005EDF0). Null when the allocation fails.
// 0x0000000140C70630
Object_140C70630* sub_0000000140C70630(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140161020*>((char*)&g_0000000141998D18)->Alloc(0x400, 4);
    return pMemory ? Construct_140C70630((Object_140C70630*)pMemory, pFirst, pSecond) : 0;
}
