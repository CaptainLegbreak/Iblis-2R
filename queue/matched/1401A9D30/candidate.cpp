#include <string.h>
struct Allocator_140167480
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern char g_0000000141998D18[];   // 0x0000000141998D18
// iblis: differs the same objects under the type names this unit uses
extern void* g_0000000141634B10[];   // 0x0000000141634B10
void* Object_1405FEA10(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405FEA10
// iblis: differs the same objects under the type names this unit uses

struct Object_1401A9D30
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x168 - 0x8];
    int n168; int n16C;                             // 0x168
    void* a170[2];                          // 0x170
    void* p180;                             // 0x180
    float f188;                             // 0x188
    char unk0x18C[4];
    void* a190[10];                         // 0x190
    void* p1E0;                             // 0x1E0
};

inline Object_1401A9D30* Construct_1401A9D30(Object_1401A9D30* pThis, void* pFirst, void* pSecond)
{
    Object_1405FEA10(pThis, pFirst, pSecond);
    pThis->pVtbl = g_0000000141634B10;
    pThis->n168 = 0; pThis->n16C = 0;
    memset(pThis->a170, 0, 24);
    pThis->f188 = 1.0f;
    memset(pThis->a190, 0, sizeof(pThis->a190));
    pThis->p1E0 = 0;
    return pThis;
}

// Allocates the 0x1E8-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x00000001401A9D30
Object_1401A9D30* sub_00000001401A9D30(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_140167480*>(g_0000000141998D18)->Alloc(0x1E8, 4);
    return pMemory ? Construct_1401A9D30((Object_1401A9D30*)pMemory, pFirst, pSecond) : 0;
}
