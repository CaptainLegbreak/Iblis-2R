#include <string.h>

struct Allocator_140C6C150
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern char g_0000000141998D18[];   // 0x0000000141998D18
// iblis: differs the same objects under the type names this unit uses
extern const char g_00000001416ABAD0[];   // 0x00000001416ABAD0
struct Base_1405FEA10
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x168 - 0x8];
    Base_1405FEA10(void* pFirst, void* pSecond);   // 0x00000001405FEA10
};

struct Slot_140C6C150
{
    int n0;                                 // 0x0
    int n4;                                 // 0x4
    int n8;                                 // 0x8

    Slot_140C6C150();   // 0x0000000140C6BF10
};

// One item: its members come from the base, which has the constructor.
struct Item_140C6C150 : Slot_140C6C150
{
};

// A string with a small local buffer: the top bit of the capacity marks the local buffer.
struct String_140C6C150
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aInline[0x10];                     // 0x18

    String_140C6C150()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000Full;
        pData[0] = 0;
    }
};

struct Vector3_140C6C150
{
    float x;                                // 0x0
    float y;                                // 0x4
    float z;                                // 0x8

    Vector3_140C6C150() : x(0), y(0), z(0) {}
};

struct Tail_140C6C150
{
    int n0;                                 // 0x0
    Vector3_140C6C150 tVector;              // 0x4
};

inline void* __cdecl operator new(size_t, void* p) noexcept { return p; }

// The step that puts the panel's own function table in place, between the base and the members.
struct Panel_140C6C150 : Base_1405FEA10
{
    Panel_140C6C150(void* pFirst, void* pSecond) : Base_1405FEA10(pFirst, pSecond)
    {
        pVtbl = g_00000001416ABAD0;
    }
};

struct Object_140C6C150 : Panel_140C6C150
{
    String_140C6C150 t168;                  // 0x168
    Item_140C6C150 aSlots[20];              // 0x190
    int n280;                               // 0x280
    String_140C6C150 t288;                  // 0x288
    Tail_140C6C150 t2B0;                    // 0x2B0

    Object_140C6C150(void* pFirst, void* pSecond) : Panel_140C6C150(pFirst, pSecond), aSlots(), n280(0), t2B0() {}
};

// Allocates the 0x2C0-byte panel from the shared allocator and constructs it. Null when the allocation fails.
// 0x0000000140C6C150
Object_140C6C150* sub_0000000140C6C150(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140C6C150*>(g_0000000141998D18)->Alloc(0x2C0, 4);
    return pMemory ? new (pMemory) Object_140C6C150(pFirst, pSecond) : 0;
}
