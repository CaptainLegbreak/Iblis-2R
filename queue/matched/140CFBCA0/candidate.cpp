class Heap_140CFBCA0
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_0000000141799E70[];   // 0x0000000141799E70

void* Object_14066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350

// The derived object: its own members after the base's.
struct Object_140CFBCA0
{
    void** pVtbl;                           // 0x00
    char aBase08[0x160];
    void* p168;                             // 0x168
    unsigned char a170[4];                  // 0x170
};

// Allocates the object from the heap, runs the base constructor with the two arguments, installs the derived vtable
// and clears the two members.
// 0x0000000140CFBCA0
void* sub_0000000140CFBCA0(void* pOwner, void* pFirst, void* pSecond)
{
    Object_140CFBCA0* pObject = (Object_140CFBCA0*)((Heap_140CFBCA0*)((char*)&g_0000000141A87F18))->Alloc(0x178, 4);
    if (pObject)
    {
        Object_14066E350(pObject, pFirst, pSecond);
        pObject->pVtbl = g_0000000141799E70;
        pObject->p168 = 0;
        pObject->a170[0] = 0;
        pObject->a170[1] = 0;
        pObject->a170[2] = 0;
        pObject->a170[3] = 0;
        return pObject;
    }
    return 0;
}
