#include <string.h>
struct Allocator_1401A4C40
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern void* g_0000000141720D60[];   // 0x0000000141720D60
void* sub_000000014066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350

struct Object_1401EC300
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x168 - 0x8];
    void* p168;                             // 0x168
    void* a170[2];                          // 0x170
    void* p180;                             // 0x180
    float f188;                             // 0x188
    char unk0x18C[4];
    void* a190[10];                         // 0x190
    void* p1E0;                             // 0x1E0
};

inline Object_1401EC300* Construct_1401EC300(Object_1401EC300* pThis, void* pFirst, void* pSecond)
{
    sub_000000014066E350(pThis, pFirst, pSecond);
    pThis->pVtbl = g_0000000141720D60;
    pThis->p168 = 0;
    memset(pThis->a170, 0, sizeof(pThis->a170));
    pThis->p180 = 0;
    pThis->f188 = 1.0f;
    memset(pThis->a190, 0, sizeof(pThis->a190));
    pThis->p1E0 = 0;
    return pThis;
}

// Allocates the 0x1E8-byte object from the shared allocator, runs the base constructor with the two arguments, then sets
// the derived class's vtable and members. Null when the allocation fails.
// 0x00000001401EC300
Object_1401EC300* sub_00000001401EC300(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<Allocator_1401A4C40*>(g_0000000141A87F18)->Alloc(0x1E8, 4);
    return pMemory ? Construct_1401EC300((Object_1401EC300*)pMemory, pFirst, pSecond) : 0;
}
