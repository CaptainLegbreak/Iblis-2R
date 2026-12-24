class Heap_140C7D340
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_00000001416ACC08[];   // 0x00000001416ACC08

void* sub_0000000140C478D0(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140C478D0

// Allocates the 0x1F8-byte object from the heap, runs the base constructor with the two arguments, installs the derived vtable and clears the fields at +0x1E8 and +0x1F0.
// 0x0000000140C7D340
void* sub_0000000140C7D340(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_140C7D340*)((char*)&g_0000000141998D18))->Alloc(0x1F0, 4);
    if (pMemory)
    {
        sub_0000000140C478D0(pMemory, pFirst, pSecond);
        *(void***)pMemory = g_00000001416ACC08;
        *(void**)((char*)pMemory + 0x1E0) = 0;
        *(int*)((char*)pMemory + 0x1E8) = 0;
        return pMemory;
    }
    return 0;
}
