class Heap_1401C9510
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

void* sub_00000001401C95E0(void* pMemory, void* pArg1, void* pArg2);   // 0x00000001401C95E0

// 0x00000001401C9510
void* sub_00000001401C9510(void* pOwner, void* pArg1, void* pArg2)
{
    void* pMemory = ((Heap_1401C9510*)((char*)&g_0000000141A87F18))->Alloc(0xCA0, 4);
    if (pMemory)
        return sub_00000001401C95E0(pMemory, pArg1, pArg2);
    return 0;
}
