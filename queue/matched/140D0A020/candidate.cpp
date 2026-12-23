class Heap_140D0A020
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_000000014179B478[];   // 0x000000014179B478

void* Object_14066E350(void* pMemory, void* pArg1, void* pArg2);   // 0x000000014066E350

// Allocates the object from the heap, runs the base constructor with the two arguments,
// clears the pointer at +0x168 and installs the derived vtable.
// 0x0000000140D0A020
void* sub_0000000140D0A020(void* pOwner, void* pArg1, void* pArg2)
{
    void* pMemory = ((Heap_140D0A020*)((char*)&g_0000000141A87F18))->Alloc(0x170, 4);
    if (pMemory)
    {
        Object_14066E350(pMemory, pArg1, pArg2);
        *(void**)((char*)pMemory + 0x168) = 0;
        *(void***)pMemory = g_000000014179B478;
        return pMemory;
    }
    return 0;
}
