struct Allocator_140CAB8B0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_00000001416B0318[];   // 0x00000001416B0318
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
void* Object_1405FEA10(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405FEA10

// An array that starts out in the storage that follows it; the top bit of its capacity says so.
struct Array_140CAB8B0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};

#pragma pack(push, 4)
struct Object_140CAB8B0
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x168 - 0x8];
    int n168;                               // 0x168
    char unk0x16C[0x170 - 0x16C];
    void* p170;                             // 0x170
    void* p178;                             // 0x178
    Array_140CAB8B0 t180;                   // 0x180
    char unk0x198[0x1C0 - 0x198];
    int n1C0;                               // 0x1C0
    char unk0x1C4[0x1C8 - 0x1C4];
    void* p1C8;                             // 0x1C8
    void* p1D0;                             // 0x1D0
    void* p1D8;                             // 0x1D8
    Array_140CAB8B0 t1E0;                   // 0x1E0
    char unk0x1F8[0x378 - 0x1F8];
    void* p378;                             // 0x378
    void* p380;                             // 0x380
    unsigned long long n388;                // 0x388
    unsigned long long n390;                // 0x390
    void* p398;                             // 0x398
    void* p3A0;                             // 0x3A0
    float f3A8;                             // 0x3A8
    char unk0x3AC[0x3B0 - 0x3AC];
    void* a3B0[2];                          // 0x3B0
    char unk0x3C0[0x3E8 - 0x3C0];
};
#pragma pack(pop)

inline Object_140CAB8B0* Construct_140CAB8B0(Object_140CAB8B0* pThis, void* pFirst, void* pSecond)
{
    Object_1405FEA10(pThis, pFirst, pSecond);
    pThis->pVtbl = g_00000001416B0318;
    pThis->n168 = 12;
    pThis->p170 = 0;
    pThis->p178 = 0;
    pThis->t180.nSize = 0;
    pThis->t180.pData = &pThis->t180 + 1;
    pThis->t180.nCapacity = 0x8000000000000005ull;
    pThis->n1C0 = 1;
    pThis->p1C8 = 0;
    pThis->p1D0 = 0;
    pThis->p1D8 = 0;
    pThis->t1E0.nSize = 0;
    pThis->t1E0.pData = &pThis->t1E0 + 1;
    pThis->t1E0.nCapacity = 0x8000000000000003ull;
    pThis->p378 = 0;
    pThis->p380 = 0;
    pThis->n388 = 0x1ull;
    pThis->n390 = 0x8ull;
    pThis->p3A0 = 0;
    pThis->p398 = 0;
    pThis->f3A8 = 1.0f;
    memset(pThis->a3B0, 0, sizeof(pThis->a3B0));
    return pThis;
}

// Allocates the 0x3E8-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x0000000140CAB8B0
Object_140CAB8B0* sub_0000000140CAB8B0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140CAB8B0*>((char*)&g_0000000141998D18)->Alloc(0x3E8, 4);
    return pMemory ? Construct_140CAB8B0((Object_140CAB8B0*)pMemory, pFirst, pSecond) : 0;
}
