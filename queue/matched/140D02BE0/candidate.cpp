struct Allocator_140D02BE0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_000000014179AA80[];   // 0x000000014179AA80
void* Object_14066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350

#pragma pack(push, 4)
struct Object_140D02BE0
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x168 - 0x8];
    void* p168;                             // 0x168
    void* p170;                             // 0x170
    void* p178;                             // 0x178
    void* p180;                             // 0x180
    void* p188;                             // 0x188
    void* p190;                             // 0x190
    void* p198;                             // 0x198
    void* p1A0;                             // 0x1A0
    void* p1A8;                             // 0x1A8
    void* p1B0;                             // 0x1B0
    void* p1B8;                             // 0x1B8
    void* p1C0;                             // 0x1C0
    void* p1C8;                             // 0x1C8
    void* p1D0;                             // 0x1D0
    int n1D8;                               // 0x1D8
    char unk0x1DC[0x1E0 - 0x1DC];
};
#pragma pack(pop)

inline Object_140D02BE0* Construct_140D02BE0(Object_140D02BE0* pThis, void* pFirst, void* pSecond)
{
    Object_14066E350(pThis, pFirst, pSecond);
    pThis->pVtbl = g_000000014179AA80;
    pThis->p168 = 0;
    pThis->p170 = 0;
    pThis->p178 = 0;
    pThis->p180 = 0;
    pThis->p188 = 0;
    pThis->p190 = 0;
    pThis->p198 = 0;
    pThis->p1A0 = 0;
    pThis->p1A8 = 0;
    pThis->p1B0 = 0;
    pThis->p1B8 = 0;
    pThis->p1C0 = 0;
    pThis->p1C8 = 0;
    pThis->p1D0 = 0;
    pThis->n1D8 = 0;
    return pThis;
}

// Allocates the 0x1E0-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x0000000140D02BE0
Object_140D02BE0* sub_0000000140D02BE0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140D02BE0*>((char*)&g_0000000141A87F18)->Alloc(0x1E0, 4);
    return pMemory ? Construct_140D02BE0((Object_140D02BE0*)pMemory, pFirst, pSecond) : 0;
}
