class Allocator_140CEC390
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern const void* const g_00000001417944E0[];   // 0x00000001417944E0

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

void* sub_0000000140190540(void* pMemory, void* pArg1, void* pArg2);   // 0x0000000140190540

struct Widget_140CEC390
{
    const void* const* pVtable;            // 0x000
    unsigned char pad008[0x1A0 - 0x8];
    long long n1A0;                          // 0x1A0
    void* p1A8;                             // 0x1A8
};

// 0x0000000140CEC390
void* sub_0000000140CEC390(void* pUnused, void* pArg1, void* pArg2)
{
    Widget_140CEC390* pWidget = (Widget_140CEC390*)reinterpret_cast<Allocator_140CEC390*>(g_0000000141A87F18)->Alloc(0x1B0, 4);
    if (pWidget)
    {
        sub_0000000140190540(pWidget, pArg1, pArg2);
        memset(&pWidget->n1A0, 0, 8);
        pWidget->pVtable = g_00000001417944E0;
        memset(&pWidget->p1A8, 0, 8);
        return pWidget;
    }
    return nullptr;
}
