class Heap_140655EA0
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_0000000141659BE0[];   // 0x0000000141659BE0

void* sub_00000001401597E0(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001401597E0
// iblis: differs this caller still passes its two arguments in rdx and r8; the constructor itself does not read them

// Allocates the object from the heap, runs the base constructor with the two arguments,
// clears the pointer at +0x1A0 and installs the derived vtable.
// 0x0000000140655EA0
void* sub_0000000140655EA0(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_140655EA0*)((char*)&g_0000000141998D18))->Alloc(0x1C8, 4);
    if (pMemory)
    {
        sub_00000001401597E0(pMemory, pFirst, pSecond);
        *(void**)((char*)pMemory + 0x1A0) = 0;
        *(void***)pMemory = g_0000000141659BE0;
        return pMemory;
    }
    return 0;
}
