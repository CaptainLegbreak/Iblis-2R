class Allocator_140CBC330
{
public:
    virtual void Slot0();
    virtual void* Alloc(long long nSize, int nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const void* const g_0000000141795458[];   // 0x0000000141795458

void* sub_00000001401F2220(void* pMemory, void* pArg1, void* pArg2);   // 0x00000001401F2220
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Widget_140CBC330
{
    const void* const* pVtable;            // 0x000
    unsigned char pad008[0x158 - 0x8];
    void* p158;                             // 0x158
    void* p160;                             // 0x160
    bool b168;                              // 0x168
};

// Allocates a 0x170-byte widget (4-byte aligned), runs the base constructor and sets up the derived part.
// 0x0000000140CBC330
void* sub_0000000140CBC330(void* pUnused, void* pArg1, void* pArg2)
{
    Widget_140CBC330* pWidget = (Widget_140CBC330*)reinterpret_cast<Allocator_140CBC330*>((char*)&g_0000000141A87F18)->Alloc(0x170, 4);
    if (pWidget)
    {
        sub_00000001401F2220(pWidget, pArg1, pArg2);
        pWidget->pVtable = g_0000000141795458;
        pWidget->p158 = 0;
        pWidget->p160 = 0;
        pWidget->b168 = false;
        return pWidget;
    }
    return nullptr;
}
