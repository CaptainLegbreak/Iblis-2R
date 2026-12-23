class Heap_1406AB070
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_00000001417443A0[];   // 0x00000001417443A0

void* Object_14066E350(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066E350

// Allocates the object from the heap, runs the base constructor with the two arguments, clears the pointer at +0x168 and installs the derived vtable.
// 0x00000001406AB070
void* sub_00000001406AB070(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_1406AB070*)((char*)&g_0000000141A87F18))->Alloc(0x170, 4);
    if (pMemory)
    {
        Object_14066E350(pMemory, pFirst, pSecond);
        *(void**)((char*)pMemory + 0x168) = 0;
        *(void***)pMemory = g_00000001417443A0;
        return pMemory;
    }
    return 0;
}
