class Heap_140CE9C60
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_0000000141798B60[];   // 0x0000000141798B60

void* Base_1406B8CB0(void* pMemory, void* pFirst, void* pSecond);   // 0x000000014066CA40

// Allocates the object from the heap, runs the base constructor with the two arguments and clears the field at +0xA88 and installs the derived vtable.
// 0x0000000140CE9C60
void* sub_0000000140CE9C60(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_140CE9C60*)((char*)&g_0000000141A87F18))->Alloc(0xA90, 4);
    if (pMemory)
    {
        Base_1406B8CB0(pMemory, pFirst, pSecond);
        *(int*)((char*)pMemory + 0xA88) = 0;
        *(void***)pMemory = g_0000000141798B60;
        return pMemory;
    }
    return 0;
}
