class Heap_140C91750
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern void* g_0000000141659548[];   // 0x0000000141659548

struct Panel_140603A00;
Panel_140603A00* sub_0000000140603A00(Panel_140603A00* pThis, const char* szName, void* pOwner);   // 0x0000000140603A00

// Allocates the object from the heap, runs the base constructor with the two arguments and installs the derived vtable.
// 0x0000000140652C80
void* sub_0000000140652C80(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_140C91750*)((char*)&g_0000000141998D18))->Alloc(0x558, 4);
    if (pMemory)
    {
        ((void*)sub_0000000140603A00((Panel_140603A00*)pMemory, (const char*)pFirst, pSecond));
        *(void***)pMemory = g_0000000141659548;
        return pMemory;
    }
    return 0;
}
