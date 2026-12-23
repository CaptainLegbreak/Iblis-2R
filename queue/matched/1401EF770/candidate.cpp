struct Allocator_1401EF770
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_00000001417210C0[];   // 0x00000001417210C0
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
void* Object_14066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350

#pragma pack(push, 4)
struct Object_1401EF770
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x168 - 0x8];
    void* a168[4];                          // 0x168
    int n188;                               // 0x188
    void* a18C[4];                          // 0x18C
    int n1AC;                               // 0x1AC
    int n1B0;                               // 0x1B0
    bool b1B4;                              // 0x1B4
    char unk0x1B5[0x1B8 - 0x1B5];
    int n1B8;                               // 0x1B8
    bool b1BC;                              // 0x1BC
    char unk0x1BD[0x1C0 - 0x1BD];
    void* p1C0;                             // 0x1C0
    void* p1C8;                             // 0x1C8
};
#pragma pack(pop)

inline Object_1401EF770* Construct_1401EF770(Object_1401EF770* pThis, void* pFirst, void* pSecond)
{
    Object_14066E350(pThis, pFirst, pSecond);
    pThis->pVtbl = g_00000001417210C0;
    memset(pThis->a168, 0, sizeof(pThis->a168));
    pThis->n188 = 0;
    memset(pThis->a18C, 0, sizeof(pThis->a18C));
    pThis->n1AC = 0;
    pThis->n1B0 = 1;
    pThis->b1B4 = false;
    pThis->n1B8 = -1;
    pThis->b1BC = true;
    pThis->p1C0 = 0;
    pThis->p1C8 = 0;
    return pThis;
}

// Allocates the 0x1D0-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x00000001401EF770
Object_1401EF770* sub_00000001401EF770(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_1401EF770*>((char*)&g_0000000141A87F18)->Alloc(0x1D0, 4);
    return pMemory ? Construct_1401EF770((Object_1401EF770*)pMemory, pFirst, pSecond) : 0;
}
