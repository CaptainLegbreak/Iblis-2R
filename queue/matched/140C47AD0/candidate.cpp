class Heap_140C47AD0
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_00000001416A8A48[];   // 0x00000001416A8A48

void* sub_0000000140C478D0(void* pMemory, void* pArg1, void* pArg2);   // 0x0000000140C478D0

// Allocates the object from the heap, runs the base constructor with the two arguments,
// clears the pointer at +0x1E8 and installs the derived vtable.
// 0x0000000140C47AD0
void* sub_0000000140C47AD0(void* pOwner, void* pArg1, void* pArg2)
{
    void* pMemory = ((Heap_140C47AD0*)((char*)&g_0000000141998D18))->Alloc(0x1E8, 4);
    if (pMemory)
    {
        sub_0000000140C478D0(pMemory, pArg1, pArg2);
        *(void**)((char*)pMemory + 0x1E0) = 0;
        *(void***)pMemory = g_00000001416A8A48;
        return pMemory;
    }
    return 0;
}
