class Heap_140C83900
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_00000001416AD768[];   // 0x00000001416AD768

void* Object_1405FEA10(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405FEA10

struct Object_140C83900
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
// 0x0000000140C83900
void* sub_0000000140C83900(void* pOwner, void* pFirst, void* pSecond)
{
    Object_140C83900* pObject = (Object_140C83900*)((Heap_140C83900*)((char*)&g_0000000141998D18))->Alloc(0x180, 4);
    if (pObject)
    {
        Object_1405FEA10(pObject, pFirst, pSecond);
        pObject->pVtbl = g_00000001416AD768;
        pObject->p168 = 0;
        pObject->p170 = 0;
        pObject->n178 = 0;
        pObject->b17C = false;
        pObject->b17D = false;
        return pObject;
    }
    return 0;
}
