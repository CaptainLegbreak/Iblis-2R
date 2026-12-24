struct Allocator_14064F1F0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_0000000141659448[];   // 0x0000000141659448
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
void* sub_00000001405E8120(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405E8120
// iblis: differs the caller passes the constructor its two arguments, which its body may never read

// An array that starts out in the storage that follows it; the top bit of its capacity says so.
struct Array_14064F1F0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
};

#pragma pack(push, 4)
struct Object_14064F1F0
{
    const void* volatile pVtbl;             // 0x000 (volatile: keeps the order of this store and the members set after it)
    char unk0x008[0x200 - 0x8];
    unsigned long long n200;                // 0x200
    void* a208[16];                         // 0x208
    int n288;                               // 0x288
    bool b28C;                              // 0x28C
    char unk0x28D[0x290 - 0x28D];
    Array_14064F1F0 t290;                   // 0x290
    char unk0x2A8[0x4128 - 0x2A8];
};
#pragma pack(pop)

inline Object_14064F1F0* Construct_14064F1F0(Object_14064F1F0* pThis, void* pFirst, void* pSecond)
{
    sub_00000001405E8120(pThis, pFirst, pSecond);
    pThis->n200 = 0x5ull;
    pThis->pVtbl = g_0000000141659448;
    memset(pThis->a208, 0, sizeof(pThis->a208));
    pThis->n288 = 0;
    pThis->b28C = false;
    pThis->t290.nSize = 0;
    pThis->t290.pData = &pThis->t290 + 1;
    pThis->t290.nCapacity = 0x80000000000003E8ull;
    return pThis;
}

// Allocates the 0x4128-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x000000014064F1F0
Object_14064F1F0* sub_000000014064F1F0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_14064F1F0*>((char*)&g_0000000141998D18)->Alloc(0x4128, 4);
    return pMemory ? Construct_14064F1F0((Object_14064F1F0*)pMemory, pFirst, pSecond) : 0;
}
