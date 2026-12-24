struct sub_000000014063F990_Heap
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern const char g_00000001416AEB50[];   // 0x00000001416AEB50

struct Object_1405E8120;
Object_1405E8120* sub_00000001405E8120(Object_1405E8120* pThis, void* pArg1, void* pArg2);   // 0x00000001405E8120

struct Widget_0000000140C8CDA0
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x200 - 0x8];
    int n200;                               // 0x200
    char unk0x204[0x4];
    void* p208;                             // 0x208
    int n210;                               // 0x210
    char unk0x214[0x4];
};

// Allocates the widget on the UI heap and constructs it on top of the 0x1405E8120 base.
// 0x0000000140C8CDA0
Widget_0000000140C8CDA0* sub_0000000140C8CDA0(void* pUnused, void* pFirst, void* pSecond)
{
    void* pMemory = reinterpret_cast<sub_000000014063F990_Heap*>((char*)&g_0000000141998D18)->Alloc(0x218, 4);
    if (pMemory)
    {
        sub_00000001405E8120((Object_1405E8120*)pMemory, pFirst, pSecond);
        Widget_0000000140C8CDA0* pWidget = static_cast<Widget_0000000140C8CDA0*>(pMemory);
        pWidget->pVtbl = g_00000001416AEB50;
        pWidget->n200 = 0;
        pWidget->p208 = nullptr;
        pWidget->n210 = 0;
        return pWidget;
    }
    return nullptr;
}
