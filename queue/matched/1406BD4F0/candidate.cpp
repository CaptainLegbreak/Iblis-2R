class Heap_140D141B0
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern void* g_0000000141745A20[];   // 0x0000000141745A20

struct Panel_1406732B0;
Panel_1406732B0* sub_00000001406732B0(Panel_1406732B0* pThis, const char* szName, void* pOwner);   // 0x00000001406732B0

// Allocates the object from the heap, runs the base constructor with the two arguments and installs the derived vtable.
// 0x00000001406BD4F0
void* sub_00000001406BD4F0(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_140D141B0*)((char*)&g_0000000141A87F18))->Alloc(0x558, 4);
    if (pMemory)
    {
        ((void*)sub_00000001406732B0((Panel_1406732B0*)pMemory, (const char*)pFirst, pSecond));
        *(void***)pMemory = g_0000000141745A20;
        return pMemory;
    }
    return 0;
}
