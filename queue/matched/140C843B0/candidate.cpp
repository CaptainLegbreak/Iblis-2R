extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct Allocator_140C843B0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_00000001416AD940[];   // 0x00000001416AD940
// iblis: differs the same objects under the type names this unit uses
void* Object_1405FEA10(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405FEA10
// iblis: differs the same objects under the type names this unit uses

// A string with a 16-byte inline buffer; the top bit of its capacity says the storage is its own buffer.
struct String_140C843B0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[16];                       // 0x18

    void Init()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000Full;
        pData[0] = 0;
    }
};

struct Array_140C843B0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    void Init()
    {
        pData = 0;
        nSize = 0;
        memset(&nCapacity, 0, 8);
    }
};

#pragma pack(push, 4)
struct Object_140C843B0
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x168 - 0x8];
    int n168; int n16C;                             // 0x168
    String_140C843B0 t170;                  // 0x170
    Array_140C843B0 t198;                   // 0x198
};
#pragma pack(pop)

inline Object_140C843B0* Construct_140C843B0(Object_140C843B0* pThis, void* pFirst, void* pSecond)
{
    Object_1405FEA10(pThis, pFirst, pSecond);
    pThis->pVtbl = g_00000001416AD940;
    pThis->n168 = 0; pThis->n16C = 0;
    pThis->t170.Init();
    pThis->t198.Init();
    return pThis;
}

// Allocates the 0x1B0-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x0000000140C843B0
Object_140C843B0* sub_0000000140C843B0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140C843B0*>((char*)&g_0000000141998D18)->Alloc(0x1B0, 4);
    return pMemory ? Construct_140C843B0((Object_140C843B0*)pMemory, pFirst, pSecond) : 0;
}
