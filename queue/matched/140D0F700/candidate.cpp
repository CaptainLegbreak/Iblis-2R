struct sub_00000001406AF190_Heap
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_000000014179C108[];   // 0x000000014179C108

struct Object_140657A60;
Object_140657A60* sub_0000000140657A60(Object_140657A60* pThis, void* pArg1, void* pArg2);   // 0x0000000140657A60

struct Widget_0000000140D0F700
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x200 - 0x8];
    int n200;                               // 0x200
    char unk0x204[0x4];
    void* p208;                             // 0x208
    int n210;                               // 0x210
    char unk0x214[0x4];
};

// Allocates the widget on the UI heap and constructs it on top of the 0x140657A60 base.
// 0x0000000140D0F700
Widget_0000000140D0F700* sub_0000000140D0F700(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<sub_00000001406AF190_Heap*>((char*)&g_0000000141A87F18)->Alloc(0x218, 4);
    if (pMemory)
    {
        sub_0000000140657A60((Object_140657A60*)pMemory, pFirst, pSecond);
        Widget_0000000140D0F700* pWidget = static_cast<Widget_0000000140D0F700*>(pMemory);
        pWidget->pVtbl = g_000000014179C108;
        pWidget->n200 = 0;
        pWidget->p208 = nullptr;
        pWidget->n210 = 0;
        return pWidget;
    }
    return nullptr;
}
