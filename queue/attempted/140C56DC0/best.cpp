struct Allocator_140C56DC0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_00000001416AA158[];   // 0x00000001416AA158
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
void* Object_1405FEA10(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405FEA10
// iblis: differs the original sets both arguments at this call; the verified constructor does not read them

#pragma pack(push, 4)
struct Object_140C56DC0
{
    const void* volatile pVtbl;             // 0x000 (volatile: the original keeps the order of this store and the members set after it)
    char unk0x008[0x168 - 0x8];
    void* p168;                             // 0x168
    void* p170;                             // 0x170
    void* p178;                             // 0x178
    void* p180;                             // 0x180
    void* p188;                             // 0x188
    void* p190;                             // 0x190
    bool b198;                              // 0x198
    bool b199;                              // 0x199
    char unk0x19A[0x1A0 - 0x19A];
    int a1A0[2];                            // 0x1A0
    void* p1A8;                             // 0x1A8
    void* p1B0;                             // 0x1B0
};
#pragma pack(pop)

inline Object_140C56DC0* Construct_140C56DC0(Object_140C56DC0* pThis, void* pFirst, void* pSecond)
{
    Object_1405FEA10(pThis, pFirst, pSecond);
    pThis->b198 = false;
    pThis->b199 = true;
    pThis->p180 = 0;
    pThis->p188 = 0;
    pThis->p190 = 0;
    pThis->pVtbl = g_00000001416AA158;
    pThis->p168 = 0;
    pThis->p170 = 0;
    pThis->p178 = 0;
    memset(pThis->a1A0, 0, sizeof(pThis->a1A0));
    pThis->p1A8 = 0;
    pThis->p1B0 = 0;
    return pThis;
}

// Allocates the 0x1B8-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x0000000140C56DC0
Object_140C56DC0* sub_0000000140C56DC0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140C56DC0*>((char*)&g_0000000141998D18)->Alloc(0x1B8, 4);
    return pMemory ? Construct_140C56DC0((Object_140C56DC0*)pMemory, pFirst, pSecond) : 0;
}
