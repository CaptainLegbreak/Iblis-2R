class Heap_1401906B0
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_000000014179BDC8[];   // 0x000000014179BDC8

void* sub_00000001401C95E0(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001401C95E0
// iblis: differs this caller still passes its two arguments in rdx and r8; the constructor itself does not read them

// Allocates the object from the heap, runs the base constructor with the two arguments and installs the derived vtable.
// 0x0000000140D0E170
void* sub_0000000140D0E170(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_1401906B0*)((char*)&g_0000000141A87F18))->Alloc(0xCA0, 4);
    if (pMemory)
    {
        sub_00000001401C95E0(pMemory, pFirst, pSecond);
        *(void***)pMemory = g_000000014179BDC8;
        return pMemory;
    }
    return 0;
}
