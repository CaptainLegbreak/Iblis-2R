class Heap_140D35330
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_0000000141794AC0[];   // 0x0000000141794AC0

void* Object_14066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350
// iblis: differs this caller still passes its two arguments in rdx and r8; the base constructor itself takes only this

// Allocates the object from the heap, runs the base constructor with the two arguments and installs the derived vtable.
// 0x0000000140CB60C0
void* sub_0000000140CB60C0(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_140D35330*)((char*)&g_0000000141A87F18))->Alloc(0x168, 4);
    if (pMemory)
    {
        Object_14066E350(pMemory, pFirst, pSecond);
        *(void***)pMemory = g_0000000141794AC0;
        return pMemory;
    }
    return 0;
}
