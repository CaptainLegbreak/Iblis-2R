class Heap_140CC8D60
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_00000001416B1D38[];   // 0x00000001416B1D38
struct Panel_140603A00;
Panel_140603A00* sub_0000000140603A00(Panel_140603A00* pThis, const char* szName, void* pOwner);   // 0x0000000140603A00
void* sub_00000001404936B0(void* pMemory, void* pArg1, void* pArg2);   // 0x00000001404936B0

// Allocates the object from the heap, runs the base constructor with the two arguments, installs the derived vtable,
// constructs the member at +0x558 with the first argument and the object, and sets the fields at +0x13F8 and +0x1400.
// 0x0000000140CC8D60
void* sub_0000000140CC8D60(void* pOwner, void* pFirst, void* pSecond)
{
    void* pMemory = ((Heap_140CC8D60*)((char*)&g_0000000141998D18))->Alloc(0x1408, 4);
    if (pMemory)
    {
        ((void*)sub_0000000140603A00((Panel_140603A00*)pMemory, (const char*)pFirst, pSecond));
        *(const char**)pMemory = g_00000001416B1D38;
        sub_00000001404936B0((char*)pMemory + 0x558, pFirst, pMemory);
        *(unsigned long long*)((char*)pMemory + 0x13F8) = 0x40000000;
        *((char*)pMemory + 0x1400) = 0;
        return pMemory;
    }
    return 0;
}
