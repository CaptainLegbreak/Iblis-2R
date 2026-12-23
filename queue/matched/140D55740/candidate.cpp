class Heap_140D55740
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_000000014179FBE0[];   // 0x000000014179FBE0

void* Object_14066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350

// Allocates the object from the heap, runs the base constructor with the two arguments, installs the derived vtable and clears the pointers at +0x168 and +0x170.
// 0x0000000140D55740
void* sub_0000000140D55740(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_140D55740*)((char*)&g_0000000141A87F18))->Alloc(0x178, 4);
    if (pMemory)
    {
        Object_14066E350(pMemory, pFirst, pSecond);
        *(void***)pMemory = g_000000014179FBE0;
        *(void**)((char*)pMemory + 0x168) = 0;
        *(void**)((char*)pMemory + 0x170) = 0;
        return pMemory;
    }
    return 0;
}
