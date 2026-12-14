class Heap_140D13790
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern void* g_000000014179C6F8[];   // 0x000000014179C6F8

void* sub_00000001402256E0(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001402256E0

// Allocates the object from the heap, runs the base constructor with the two arguments and clears the field at +0x230 and installs the derived vtable.
// 0x0000000140D13790
void* sub_0000000140D13790(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_140D13790*)g_0000000141A87F18)->Alloc(0x238, 4);
    if (pMemory)
    {
        sub_00000001402256E0(pMemory, pFirst, pSecond);
        *(int*)((char*)pMemory + 0x230) = -1;
        *(void***)pMemory = g_000000014179C6F8;
        return pMemory;
    }
    return 0;
}
