class Heap_140680C00
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_000000014173FCF8[];   // 0x000000014173FCF8

void* sub_0000000140680400(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140680400

// Allocates the object from the heap, runs the base constructor with the two arguments, clears the pointer at +0x12C8 and installs the derived vtable.
// 0x0000000140680C00
void* sub_0000000140680C00(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_140680C00*)((char*)&g_0000000141A87F18))->Alloc(0x12D0, 4);
    if (pMemory)
    {
        sub_0000000140680400(pMemory, pFirst, pSecond);
        *(void**)((char*)pMemory + 0x12C8) = 0;
        *(void***)pMemory = g_000000014173FCF8;
        return pMemory;
    }
    return 0;
}
