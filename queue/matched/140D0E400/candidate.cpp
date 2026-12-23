class Heap_140D0E400
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_000000014179BEC0[];   // 0x000000014179BEC0

void* sub_0000000140CC29B0(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140CC29B0

// Allocates the object from the heap, runs the base constructor with the two arguments and clears the field at +0x1E8 and installs the derived vtable.
// 0x0000000140D0E400
void* sub_0000000140D0E400(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_140D0E400*)((char*)&g_0000000141A87F18))->Alloc(0x1F0, 4);
    if (pMemory)
    {
        sub_0000000140CC29B0(pMemory, pFirst, pSecond);
        *(int*)((char*)pMemory + 0x1E8) = 0;
        *(void***)pMemory = g_000000014179BEC0;
        return pMemory;
    }
    return 0;
}
