#include <cstring>

class Heap_1405EDEA0
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_0000000141650DE8[];   // 0x0000000141650DE8

void* Object_1405FEA10(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405FEA10

struct Object_1405EDEA0
{
    void** pVtbl;                               // 0x000
    char unk0x008[0x160];
    float a168[2];                              // 0x168
    float f170;                                 // 0x170
};

// Allocates the object from the heap, runs the base constructor with the two arguments, installs the derived vtable
// and clears the derived class's two members.
// 0x00000001405EDEA0
void* sub_00000001405EDEA0(void* pOwner, void* pFirst, void* pSecond)
{
    Object_1405EDEA0* pObject = (Object_1405EDEA0*)((Heap_1405EDEA0*)((char*)&g_0000000141998D18))->Alloc(0x178, 4);
    if (pObject)
    {
        Object_1405FEA10(pObject, pFirst, pSecond);
        pObject->pVtbl = g_0000000141650DE8;
        memset(pObject->a168, 0, sizeof(pObject->a168));
        pObject->f170 = 2.0f;
        return pObject;
    }
    return 0;
}
