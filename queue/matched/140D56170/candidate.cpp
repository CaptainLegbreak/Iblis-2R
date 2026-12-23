class Heap_140D56170
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_000000014179FD68[];   // 0x000000014179FD68

void* Object_14066E350(void* pMemory, void* pArg1, void* pArg2);   // 0x000000014066E350

// Allocates the object from the heap, runs the base constructor with the two arguments,
// clears the pointer at +0x168 and installs the derived vtable.
// 0x0000000140D56170
void* sub_0000000140D56170(void* pOwner, void* pArg1, void* pArg2)
{
    void* pMemory = ((Heap_140D56170*)((char*)&g_0000000141A87F18))->Alloc(0x170, 4);
    if (pMemory)
    {
        Object_14066E350(pMemory, pArg1, pArg2);
        *(void**)((char*)pMemory + 0x168) = 0;
        *(void***)pMemory = g_000000014179FD68;
        return pMemory;
    }
    return 0;
}
