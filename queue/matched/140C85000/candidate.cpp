extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct Allocator_140C85000
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_00000001416ADBA0[];   // 0x00000001416ADBA0
void* Object_1405FEA10(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405FEA10

struct Object_140C85000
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

inline Object_140C85000* Construct_140C85000(Object_140C85000* pThis, void* pFirst, void* pSecond)
{
    Object_1405FEA10(pThis, pFirst, pSecond);
    pThis->b190 = true;
    pThis->pVtbl = g_00000001416ADBA0;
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
// 0x0000000140C85000
Object_140C85000* sub_0000000140C85000(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140C85000*>((char*)&g_0000000141998D18)->Alloc(0x1B0, 4);
    return pMemory ? Construct_140C85000((Object_140C85000*)pMemory, pFirst, pSecond) : 0;
}
