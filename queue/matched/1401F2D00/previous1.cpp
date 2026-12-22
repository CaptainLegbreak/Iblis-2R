class Heap_1401F2D00
{
public:
    virtual void v0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18

void* sub_00000001401F2DD0(void* pMemory, void* pArg1, void* pArg2);   // 0x00000001401F2DD0

// 0x00000001401F2D00
void* sub_00000001401F2D00(void* pOwner, void* pArg1, void* pArg2)
{
    void* pMemory = ((Heap_1401F2D00*)g_0000000141A87F18)->Alloc(0x5D8, 4);
    if (pMemory)
        return sub_00000001401F2DD0(pMemory, pArg1, pArg2);
    return 0;
}
