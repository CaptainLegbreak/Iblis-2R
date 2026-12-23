class Heap_140CB6CF0
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_0000000141794C78[];   // 0x0000000141794C78

struct sub_0000000140CB6CF0_Obj
{
    void** pVtbl;
    char pad8[0x198];
    void* p1A0;
    void* p1A8;
    void* p1B0;
};

void* sub_0000000140190540(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140190540
// iblis: differs this caller still passes its two arguments in rdx and r8; the constructor itself does not read them

// Allocates the object from the heap, runs the base constructor with the two arguments, installs the derived vtable
// and clears the three members the derived class adds.
// 0x0000000140CB6CF0
void* sub_0000000140CB6CF0(void* pOwner, void* pFirst, void* pSecond)
{
    sub_0000000140CB6CF0_Obj* pObj = (sub_0000000140CB6CF0_Obj*)((Heap_140CB6CF0*)((char*)&g_0000000141A87F18))->Alloc(0x1B8, 4);
    if (pObj)
    {
        sub_0000000140190540(pObj, pFirst, pSecond);
        pObj->pVtbl = g_0000000141794C78;
        pObj->p1A0 = 0;
        pObj->p1A8 = 0;
        pObj->p1B0 = 0;
        return pObj;
    }
    return 0;
}
