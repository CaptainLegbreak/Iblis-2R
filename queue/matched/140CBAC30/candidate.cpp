// Allocates the object from the heap, runs the base constructor with the two arguments, installs the derived vtable
// and sets its flag at +0x168 to false and its mode at +0x16C to 2.
class Heap_140D35330
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_0000000141795358[];   // 0x0000000141795358

void* Object_14066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350
// iblis: differs this caller still passes its two arguments in rdx and r8; the base constructor itself takes only this

struct Object_0000000140CBAC30
{
    void** pVtbl;                           // 0x000
    char pad008[0x160];
    bool b168;                              // 0x168
    char pad169[3];
    int nMode;                              // 0x16C
};

// 0x0000000140CBAC30
void* sub_0000000140CBAC30(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_140D35330*)((char*)&g_0000000141A87F18))->Alloc(0x170, 4);
    if (pMemory)
    {
        Object_14066E350(pMemory, pFirst, pSecond);
        Object_0000000140CBAC30* pObject = (Object_0000000140CBAC30*)pMemory;
        pObject->b168 = false;
        pObject->pVtbl = g_0000000141795358;
        pObject->nMode = 2;
        return pObject;
    }
    return 0;
}
