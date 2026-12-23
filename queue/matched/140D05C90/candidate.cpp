class Heap_140D05C90
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_000000014179ACC8[];   // 0x000000014179ACC8

void* Object_14066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350

struct Object_140D05C90
{
    void** pVtbl;                               // 0x000
    char unk0x008[0x160];
    void* p168;                                 // 0x168
    void* p170;                                 // 0x170
    int n178;                                   // 0x178
    bool b17C;                                  // 0x17C
    bool b17D;                                  // 0x17D
};

// Allocates the object from the heap, runs the base constructor with the two arguments, installs the derived vtable
// and clears the derived class's members.
// 0x0000000140D05C90
void* sub_0000000140D05C90(void* pOwner, void* pFirst, void* pSecond)
{
    Object_140D05C90* pObject = (Object_140D05C90*)((Heap_140D05C90*)((char*)&g_0000000141A87F18))->Alloc(0x180, 4);
    if (pObject)
    {
        Object_14066E350(pObject, pFirst, pSecond);
        pObject->pVtbl = g_000000014179ACC8;
        pObject->p168 = 0;
        pObject->p170 = 0;
        pObject->n178 = 0;
        pObject->b17C = false;
        pObject->b17D = false;
        return pObject;
    }
    return 0;
}
