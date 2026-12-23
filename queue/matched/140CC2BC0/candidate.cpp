class Heap_140CC2BC0
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_0000000141795DC0[];   // 0x0000000141795DC0

void* sub_0000000140CC29B0(void* pMemory, void* pArg1, void* pArg2);   // 0x0000000140CC29B0

// Allocates the object from the heap, runs the base constructor with the two arguments,
// clears the pointer at +0x1E8 and installs the derived vtable.
// 0x0000000140CC2BC0
void* sub_0000000140CC2BC0(void* pOwner, void* pArg1, void* pArg2)
{
    void* pMemory = ((Heap_140CC2BC0*)((char*)&g_0000000141A87F18))->Alloc(0x1F0, 4);
    if (pMemory)
    {
        sub_0000000140CC29B0(pMemory, pArg1, pArg2);
        *(void**)((char*)pMemory + 0x1E8) = 0;
        *(void***)pMemory = g_0000000141795DC0;
        return pMemory;
    }
    return 0;
}
