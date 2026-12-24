class Heap_140C36710
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_00000001416A6DC0[];   // 0x00000001416A6DC0

struct sub_0000000140C36710_Obj
{
    void** pVtbl;
    char pad8[0x160];
    void* p168;
    void* p170;
    void* p178;
};

void* Object_1405FEA10(void* pMemory, void* pArg1, void* pArg2);   // 0x00000001405FEA10

// Allocates the object from the heap, runs the base constructor with the two arguments, installs the derived vtable
// and clears the three members the derived class adds.
// 0x0000000140C36710
void* sub_0000000140C36710(void* pOwner, void* pFirst, void* pSecond)
{
    sub_0000000140C36710_Obj* pObj = (sub_0000000140C36710_Obj*)((Heap_140C36710*)((char*)&g_0000000141998D18))->Alloc(0x180, 4);
    if (pObj)
    {
        Object_1405FEA10(pObj, pFirst, pSecond);
        pObj->pVtbl = g_00000001416A6DC0;
        pObj->p168 = 0;
        pObj->p170 = 0;
        pObj->p178 = 0;
        return pObj;
    }
    return 0;
}
