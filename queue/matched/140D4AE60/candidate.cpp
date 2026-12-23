class Heap_1401906B0
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_000000014179EFE8[];   // 0x000000014179EFE8

void* sub_0000000140190540(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140190540
// iblis: differs this caller still passes its two arguments in rdx and r8; the constructor itself does not read them

// Allocates the object from the heap, runs the base constructor with the two arguments and installs the derived vtable.
// 0x0000000140D4AE60
void* sub_0000000140D4AE60(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_1401906B0*)((char*)&g_0000000141A87F18))->Alloc(0x1B0, 4);
    if (pMemory)
    {
        sub_0000000140190540(pMemory, pFirst, pSecond);
        *(void***)pMemory = g_000000014179EFE8;
        return pMemory;
    }
    return 0;
}
