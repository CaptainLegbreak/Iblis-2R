class Heap_140CD14E0
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_00000001416B25E8[];   // 0x00000001416B25E8

void* Object_1405FEA10(void* pMemory, void* pFirst, void* pSecond);   // 0x00000001405FEA10

// Allocates the object from the heap, runs the base constructor with the two arguments, installs the derived vtable and clears the pointers at +0x168 and +0x170.
// 0x0000000140CD14E0
void* sub_0000000140CD14E0(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_140CD14E0*)((char*)&g_0000000141998D18))->Alloc(0x178, 4);
    if (pMemory)
    {
        Object_1405FEA10(pMemory, pFirst, pSecond);
        *(void***)pMemory = g_00000001416B25E8;
        *(void**)((char*)pMemory + 0x168) = 0;
        *(void**)((char*)pMemory + 0x170) = 0;
        return pMemory;
    }
    return 0;
}
