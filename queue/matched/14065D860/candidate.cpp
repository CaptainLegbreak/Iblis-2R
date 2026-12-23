#include <cstring>

class Heap_14065D860
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_000000014173DA60[];   // 0x000000014173DA60

void* Object_14066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350

struct Object_14065D860
{
    void** pVtbl;                               // 0x000
    char unk0x008[0x160];
    float a168[2];                              // 0x168
    float f170;                                 // 0x170
};

// Allocates the object from the heap, runs the base constructor with the two arguments, installs the derived vtable
// and clears the derived class's two members.
// 0x000000014065D860
void* sub_000000014065D860(void* pOwner, void* pFirst, void* pSecond)
{
    Object_14065D860* pObject = (Object_14065D860*)((Heap_14065D860*)((char*)&g_0000000141A87F18))->Alloc(0x178, 4);
    if (pObject)
    {
        Object_14066E350(pObject, pFirst, pSecond);
        pObject->pVtbl = g_000000014173DA60;
        memset(pObject->a168, 0, sizeof(pObject->a168));
        pObject->f170 = 2.0f;
        return pObject;
    }
    return 0;
}
