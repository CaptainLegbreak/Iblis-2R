class Heap_140CB2DD0
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_0000000141794378[];   // 0x0000000141794378

struct sub_0000000140CB2DD0_Obj
{
    void** pVtbl;
    char pad8[0x160];
    void* p168;
    void* p170;
    void* p178;
};

void* Object_14066E350(void* pMemory, void* pArg1, void* pArg2);   // 0x000000014066E350

// Allocates the object from the heap, runs the base constructor with the two arguments, installs the derived vtable
// and clears the three members the derived class adds.
// 0x0000000140CB2DD0
void* sub_0000000140CB2DD0(void* pOwner, void* pFirst, void* pSecond)
{
    sub_0000000140CB2DD0_Obj* pObj = (sub_0000000140CB2DD0_Obj*)((Heap_140CB2DD0*)((char*)&g_0000000141A87F18))->Alloc(0x180, 4);
    if (pObj)
    {
        Object_14066E350(pObj, pFirst, pSecond);
        pObj->pVtbl = g_0000000141794378;
        pObj->p168 = 0;
        pObj->p170 = 0;
        pObj->p178 = 0;
        return pObj;
    }
    return 0;
}
