class Heap_140C87B80
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_00000001416ADF18[];   // 0x00000001416ADF18

void* Object_1405FEA10(void* pMemory, void* pArg1, void* pArg2);   // 0x00000001405FEA10

// Allocates the object from the heap, runs the base constructor with the two arguments,
// clears the pointer at +0x168 and installs the derived vtable.
// 0x0000000140C87B80
void* sub_0000000140C87B80(void* pOwner, void* pArg1, void* pArg2)
{
    void* pMemory = ((Heap_140C87B80*)((char*)&g_0000000141998D18))->Alloc(0x170, 4);
    if (pMemory)
    {
        Object_1405FEA10(pMemory, pArg1, pArg2);
        *(void**)((char*)pMemory + 0x168) = 0;
        *(void***)pMemory = g_00000001416ADF18;
        return pMemory;
    }
    return 0;
}
