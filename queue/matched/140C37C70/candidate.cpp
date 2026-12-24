// Allocates the object from the heap, runs the base constructor with the two arguments, installs the derived vtable
// and
// sets its members, among them the mode at +0x8B8.
#include <new>
class Heap_140CB23A0
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_00000001416A72C8[];   // 0x00000001416A72C8

void* sub_000000014060E770(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014060E770
// iblis: differs this caller still passes its two arguments in rdx and r8; the base constructor itself takes only this

struct Item_140C37C70
{
    int nId;
    int aValues[3] = {};
};
struct Object_140C37C70
{
    void** pVtbl;                           // 0x000
    char pad008[0x828];
    bool b830;                              // 0x830
    void* aPointers[12];                    // 0x838
    Item_140C37C70 tFirst;                  // 0x898
    Item_140C37C70 tSecond;                 // 0x8A8
    int nMode;                              // 0x8B8
};
// 0x0000000140C37C70
void* sub_0000000140C37C70(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_140CB23A0*)((char*)&g_0000000141998D18))->Alloc(0x8C0, 4);
    if (pMemory)
    {
        sub_000000014060E770(pMemory, pFirst, pSecond);
        Object_140C37C70* pObject = (Object_140C37C70*)pMemory;
        pObject->b830 = false;
        pObject->pVtbl = g_00000001416A72C8;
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
        new (&pObject->tFirst) Item_140C37C70();
        new (&pObject->tSecond) Item_140C37C70();
        pObject->nMode = 2;
        return pObject;
    }
    return 0;
}
