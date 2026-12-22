extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
class Heap_14065D860
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern void* g_000000014173DA60[];   // 0x000000014173DA60

void* sub_000000014066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350

struct Object_14065D860
{
    void** pVtbl;                               // 0x000
    char unk0x008[0x160];
    int n168;
    int n16C;                                 // 0x168
    float f170;                                 // 0x170
};

// Allocates the object from the heap, runs the base constructor with the two arguments, installs the derived vtable
// and initialises the derived class's two members.
// 0x000000014065D860
void* sub_000000014065D860(void* pOwner, void* pFirst, void* pSecond)
{
    Object_14065D860* pObject = (Object_14065D860*)((Heap_14065D860*)g_0000000141A87F18)->Alloc(0x178, 4);
    if (pObject)
    {
        sub_000000014066E350(pObject, pFirst, pSecond);
        pObject->pVtbl = g_000000014173DA60;
        pObject->n168 = 0;
        pObject->n16C = 0;
        _ReadWriteBarrier();
        pObject->f170 = 2.0f;
        return pObject;
    }
    return 0;
}
