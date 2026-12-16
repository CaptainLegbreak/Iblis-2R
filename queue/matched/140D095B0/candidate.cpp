class Heap_140D095B0
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern void* g_000000014179B2D8[];   // 0x000000014179B2D8

void* sub_0000000140666EE0(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140666EE0

// Allocates the object from the heap, runs the base constructor with the two arguments, installs the derived vtable and clears the pointers at +0x88 and +0x90.
// 0x0000000140D095B0
void* sub_0000000140D095B0(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_140D095B0*)g_0000000141A87F18)->Alloc(0x98, 4);
    if (pMemory)
    {
        sub_0000000140666EE0(pMemory, pFirst, pSecond);
        *(void***)pMemory = g_000000014179B2D8;
        *(void**)((char*)pMemory + 0x88) = 0;
        *(void**)((char*)pMemory + 0x90) = 0;
        return pMemory;
    }
    return 0;
}
