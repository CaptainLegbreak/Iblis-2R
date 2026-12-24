class Heap_140C90D20
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_00000001416AF140[];   // 0x00000001416AF140

void* Control_14064A530(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001401E1A40

// Allocates the object from the heap, runs the base constructor with the two arguments and clears the field at +0x230 and installs the derived vtable.
// 0x0000000140C90D20
void* sub_0000000140C90D20(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_140C90D20*)((char*)&g_0000000141998D18))->Alloc(0x238, 4);
    if (pMemory)
    {
        Control_14064A530(pMemory, pFirst, pSecond);
        *(int*)((char*)pMemory + 0x230) = -1;
        *(void***)pMemory = g_00000001416AF140;
        return pMemory;
    }
    return 0;
}
