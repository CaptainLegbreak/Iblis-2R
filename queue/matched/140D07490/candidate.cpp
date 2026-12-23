extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct Allocator_140D07490
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_000000014179B0C8[];   // 0x000000014179B0C8
void* Object_14066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350

struct Object_140D07490
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x168 - 0x8];
    void* p168;                             // 0x168
    void* p170;                             // 0x170
    void* p178;                             // 0x178
    int n180;                               // 0x180
    void* p188;                             // 0x188
    bool b190;                              // 0x190
    int n194;                               // 0x194
    void* p198;                             // 0x198
    void* p1A0;                             // 0x1A0
    unsigned short n1A8;                    // 0x1A8
    bool b1AA;                              // 0x1AA
};

inline Object_140D07490* Construct_140D07490(Object_140D07490* pThis, void* pFirst, void* pSecond)
{
    Object_14066E350(pThis, pFirst, pSecond);
    pThis->b190 = true;
    pThis->pVtbl = g_000000014179B0C8;
    pThis->p168 = 0;
    pThis->p170 = 0;
    pThis->p178 = 0;
    pThis->n180 = 0;
    pThis->p188 = 0;
    pThis->n194 = 0x45;
    memset(&pThis->p198, 0, sizeof(pThis->p198));
    pThis->p1A0 = 0;
    pThis->n1A8 = 0xFFFF;
    pThis->b1AA = false;
    return pThis;
}

// Allocates the 0x1B0-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x0000000140D07490
Object_140D07490* sub_0000000140D07490(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140D07490*>((char*)&g_0000000141A87F18)->Alloc(0x1B0, 4);
    return pMemory ? Construct_140D07490((Object_140D07490*)pMemory, pFirst, pSecond) : 0;
}
