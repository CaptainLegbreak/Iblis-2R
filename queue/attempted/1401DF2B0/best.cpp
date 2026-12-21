// Allocates the object from the heap, runs the base constructor with the two arguments, installs the derived vtable,
// clears the count at +0x168 and sets the eight slots after it to 0xFF (unused).
class Heap_14014D640
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern void* g_00000001417205A8[];   // 0x00000001417205A8
void* sub_000000014066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350
struct Object_1401DF2B0
{
    void** pVtbl;                           // 0x000
    char aUnk008[0x160];
    int nCount;                             // 0x168
    int aSlots[8];                          // 0x16C
    char aUnk18C[0xC];
};
// 0x00000001401DF2B0
void* sub_00000001401DF2B0(void* pOwner, void* pFirst, void* pSecond)
{
    Object_1401DF2B0* pObject = (Object_1401DF2B0*)((Heap_14014D640*)g_0000000141A87F18)->Alloc(0x198, 4);
    if (pObject)
    {
        sub_000000014066E350(pObject, pFirst, pSecond);
        pObject->nCount = 0;
        pObject->pVtbl = g_00000001417205A8;
        pObject->aSlots[0] = 0xFF;
        pObject->aSlots[1] = 0xFF;
        pObject->aSlots[2] = 0xFF;
        pObject->aSlots[3] = 0xFF;
        pObject->aSlots[4] = 0xFF;
        pObject->aSlots[5] = 0xFF;
        pObject->aSlots[6] = 0xFF;
        pObject->aSlots[7] = 0xFF;
        return pObject;
    }
    return pObject;
}
