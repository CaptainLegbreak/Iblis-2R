class Heap_1406C5780
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_00000001417467B8[];   // 0x00000001417467B8

void* sub_0000000140190540(void* pMemory, void* pFirst, void* pSecond);   // 0x0000000140190540
// iblis: differs this caller still passes its two arguments in rdx and r8; the constructor itself does not read them

// Allocates the object from the heap, runs the base constructor with the two arguments,
// clears the pointer at +0x1A0 and installs the derived vtable.
// 0x00000001406C5780
void* sub_00000001406C5780(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_1406C5780*)((char*)&g_0000000141A87F18))->Alloc(0x1C8, 4);
    if (pMemory)
    {
        sub_0000000140190540(pMemory, pFirst, pSecond);
        *(void**)((char*)pMemory + 0x1A0) = 0;
        *(void***)pMemory = g_00000001417467B8;
        return pMemory;
    }
    return 0;
}
