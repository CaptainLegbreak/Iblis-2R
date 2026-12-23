class Heap_140D4CAE0
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_000000014179F2F8[];   // 0x000000014179F2F8
struct Panel_1406732B0;
Panel_1406732B0* sub_00000001406732B0(Panel_1406732B0* pThis, const char* szName, void* pOwner);   // 0x00000001406732B0
void* sub_00000001404DFE90(void* pMemory, void* pArg1, void* pArg2);   // 0x00000001404DFE90

// Allocates the object from the heap, runs the base constructor with the two arguments, installs the derived vtable,
// constructs the member at +0x558 with the first argument and the object, and sets the fields at +0x13F8 and +0x1400.
// 0x0000000140D4CAE0
void* sub_0000000140D4CAE0(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_140D4CAE0*)((char*)&g_0000000141A87F18))->Alloc(0x1408, 4);
    if (pMemory)
    {
        ((void*)sub_00000001406732B0((Panel_1406732B0*)pMemory, (const char*)pFirst, pSecond));
        *(const char**)pMemory = g_000000014179F2F8;
        sub_00000001404DFE90((char*)pMemory + 0x558, pFirst, pMemory);
        *(unsigned long long*)((char*)pMemory + 0x13F8) = 0x40000000;
        *((char*)pMemory + 0x1400) = 0;
        return pMemory;
    }
    return 0;
}
