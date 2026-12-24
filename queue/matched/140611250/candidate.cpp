class Heap_140611250
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_0000000141653070[];   // 0x0000000141653070

void* sub_0000000140610A60(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140610A60

// Allocates the object from the heap, runs the base constructor with the two arguments, clears the pointer at +0x12C8 and installs the derived vtable.
// 0x0000000140611250
void* sub_0000000140611250(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_140611250*)((char*)&g_0000000141998D18))->Alloc(0x12D0, 4);
    if (pMemory)
    {
        sub_0000000140610A60(pMemory, pFirst, pSecond);
        *(void**)((char*)pMemory + 0x12C8) = 0;
        *(void***)pMemory = g_0000000141653070;
        return pMemory;
    }
    return 0;
}
