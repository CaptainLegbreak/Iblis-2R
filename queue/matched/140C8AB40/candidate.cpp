class Heap_140C8AB40
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_00000001416AE728[];   // 0x00000001416AE728

void* sub_0000000140C478D0(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140C478D0

// Allocates the object from the heap, runs the base constructor with the two arguments and clears the field at +0x1E8 and installs the derived vtable.
// 0x0000000140C8AB40
void* sub_0000000140C8AB40(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_140C8AB40*)((char*)&g_0000000141998D18))->Alloc(0x1E8, 4);
    if (pMemory)
    {
        sub_0000000140C478D0(pMemory, pFirst, pSecond);
        *(int*)((char*)pMemory + 0x1E0) = 0;
        *(void***)pMemory = g_00000001416AE728;
        return pMemory;
    }
    return 0;
}
