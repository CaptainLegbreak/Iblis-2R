class Heap_140C3BB70
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_00000001416A78A8[];   // 0x00000001416A78A8

struct sub_0000000140C3BB70_Obj
{
    void** pVtbl;
    char pad8[0x198];
    void* p1A0;
    void* p1A8;
    void* p1B0;
};

void* sub_00000001401597E0(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001401597E0
// iblis: differs this caller still passes its two arguments in rdx and r8; the constructor itself does not read them

// Allocates the object from the heap, runs the base constructor with the two arguments, installs the derived vtable
// and clears the three members the derived class adds.
// 0x0000000140C3BB70
void* sub_0000000140C3BB70(void* pOwner, void* pFirst, void* pSecond)
{
    sub_0000000140C3BB70_Obj* pObj = (sub_0000000140C3BB70_Obj*)((Heap_140C3BB70*)((char*)&g_0000000141998D18))->Alloc(0x1B8, 4);
    if (pObj)
    {
        sub_00000001401597E0(pObj, pFirst, pSecond);
        pObj->pVtbl = g_00000001416A78A8;
        pObj->p1A0 = 0;
        pObj->p1A8 = 0;
        pObj->p1B0 = 0;
        return pObj;
    }
    return 0;
}
