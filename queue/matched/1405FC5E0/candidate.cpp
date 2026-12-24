#include <new>

struct Allocator_1405FC5E0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_00000001416338B0[];   // 0x00000001416338B0
struct Owner_1401AFA50
{
    Owner_1401AFA50(void* pFirst, void* pSecond);   // 0x00000001401AFA50
};

// A string with a 16-byte inline buffer; the top bit of its capacity says the storage is its own buffer.
struct String_1405FC5E0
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

#pragma pack(push, 4)
struct Object_1405FC5E0
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x108 - 0x8];
    String_1405FC5E0 t108;                  // 0x108
    void* p130;                             // 0x130
    void* p138;                             // 0x138
};
#pragma pack(pop)

inline Object_1405FC5E0* Construct_1405FC5E0(Object_1405FC5E0* pThis, void* pFirst, void* pSecond)
{
    ((void*)new (pThis) Owner_1401AFA50(pFirst, pSecond));
    pThis->pVtbl = g_00000001416338B0;
    pThis->t108.Init();
    pThis->p130 = 0;
    pThis->p138 = 0;
    return pThis;
}

// Allocates the 0x140-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x00000001405FC5E0
Object_1405FC5E0* sub_00000001405FC5E0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_1405FC5E0*>((char*)&g_0000000141998D18)->Alloc(0x140, 4);
    return pMemory ? Construct_1405FC5E0((Object_1405FC5E0*)pMemory, pFirst, pSecond) : 0;
}
