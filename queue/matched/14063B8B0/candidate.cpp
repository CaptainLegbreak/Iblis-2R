class Heap_14063B8B0
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_00000001416577D0[];   // 0x00000001416577D0

void* Object_1405FEA10(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405FEA10

// Allocates the object from the heap, runs the base constructor with the two arguments, clears the pointer at +0x168 and installs the derived vtable.
// 0x000000014063B8B0
void* sub_000000014063B8B0(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_14063B8B0*)((char*)&g_0000000141998D18))->Alloc(0x170, 4);
    if (pMemory)
    {
        Object_1405FEA10(pMemory, pFirst, pSecond);
        *(void**)((char*)pMemory + 0x168) = 0;
        *(void***)pMemory = g_00000001416577D0;
        return pMemory;
    }
    return 0;
}
