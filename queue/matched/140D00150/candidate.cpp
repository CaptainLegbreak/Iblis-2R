class Heap_140D00150
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_000000014179A380[];   // 0x000000014179A380

void* sub_0000000140CC29B0(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140CC29B0

// Allocates the 0x1F8-byte object from the heap, runs the base constructor with the two arguments, installs the derived vtable and clears the fields at +0x1E8 and +0x1F0.
// 0x0000000140D00150
void* sub_0000000140D00150(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_140D00150*)((char*)&g_0000000141A87F18))->Alloc(0x1F8, 4);
    if (pMemory)
    {
        sub_0000000140CC29B0(pMemory, pFirst, pSecond);
        *(void***)pMemory = g_000000014179A380;
        *(void**)((char*)pMemory + 0x1E8) = 0;
        *(int*)((char*)pMemory + 0x1F0) = 0;
        return pMemory;
    }
    return 0;
}
