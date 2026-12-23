// Allocates the object from the heap, runs the base constructor with the two arguments, installs the derived vtable
// and
// sets its members, among them the mode at +0x8B8.
#include <new>
class Heap_140D35330
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_0000000141794880[];   // 0x0000000141794880

void* sub_000000014067E100(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014067E100
// iblis: differs this caller still passes its two arguments in rdx and r8; the base constructor itself takes only this

struct Item_140CB4460
{
    int nId;
    int aValues[3] = {};
};
struct Object_140CB4460
{
    void** pVtbl;                           // 0x000
    char pad008[0x828];
    bool b830;                              // 0x830
    void* aPointers[12];                    // 0x838
    Item_140CB4460 tFirst;                  // 0x898
    Item_140CB4460 tSecond;                 // 0x8A8
    int nMode;                              // 0x8B8
};
// 0x0000000140CB4460
void* sub_0000000140CB4460(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_140D35330*)((char*)&g_0000000141A87F18))->Alloc(0x8C0, 4);
    if (pMemory)
    {
        sub_000000014067E100(pMemory, pFirst, pSecond);
        Object_140CB4460* pObject = (Object_140CB4460*)pMemory;
        pObject->b830 = false;
        pObject->pVtbl = g_0000000141794880;
        pObject->aPointers[0] = 0;
        pObject->aPointers[1] = 0;
        pObject->aPointers[2] = 0;
        pObject->aPointers[3] = 0;
        pObject->aPointers[4] = 0;
        pObject->aPointers[5] = 0;
        pObject->aPointers[6] = 0;
        pObject->aPointers[7] = 0;
        pObject->aPointers[8] = 0;
        pObject->aPointers[9] = 0;
        pObject->aPointers[10] = 0;
        pObject->aPointers[11] = 0;
        new (&pObject->tFirst) Item_140CB4460();
        new (&pObject->tSecond) Item_140CB4460();
        pObject->nMode = 2;
        return pObject;
    }
    return 0;
}
