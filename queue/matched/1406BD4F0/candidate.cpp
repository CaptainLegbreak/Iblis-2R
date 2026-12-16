class Heap_140D141B0
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern void* g_000000014179C890[];   // 0x0000000141745A20

void* sub_00000001406732B0(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001406732B0

// Allocates the object from the heap, runs the base constructor with the two arguments and installs the derived vtable.
// 0x00000001406BD4F0
void* sub_00000001406BD4F0(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_140D141B0*)g_0000000141A87F18)->Alloc(0x558, 4);
    if (pMemory)
    {
        sub_00000001406732B0(pMemory, pFirst, pSecond);
        *(void***)pMemory = g_000000014179C890;
        return pMemory;
    }
    return 0;
}
