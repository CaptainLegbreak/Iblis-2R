extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
struct sub_00000001406AF190_Heap
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern const char g_0000000141799E70[];   // 0x0000000141799E70

void* sub_000000014066E350(void* pMemory, void* pArg1, void* pArg2);   // 0x000000014066E350

struct Widget_0000000140CFBCA0
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x168 - 0x8];
    void* p168;                             // 0x168
    int n170;                               // 0x170
    char unk0x174[0x4];
};

// Allocates the widget on the UI heap and constructs it on top of the 0x14066E350 base.
// 0x0000000140CFBCA0
Widget_0000000140CFBCA0* sub_0000000140CFBCA0(void* pUnused, void* pArg1, void* pArg2)
{
    void* pMemory = reinterpret_cast<sub_00000001406AF190_Heap*>(g_0000000141A87F18)->Alloc(0x178, 4);
    if (pMemory)
    {
        sub_000000014066E350(pMemory, pArg1, pArg2);
        Widget_0000000140CFBCA0* pWidget = static_cast<Widget_0000000140CFBCA0*>(pMemory);
        memset(&pWidget->p168, 0, 8);
        _ReadWriteBarrier();
        pWidget->pVtbl = g_0000000141799E70;
        Widget_0000000140CFBCA0* pRet = pWidget;
        _ReadWriteBarrier();
        memset(&pWidget->n170, 0, 4);
        return pRet;
    }
    return nullptr;
}
