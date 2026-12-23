#include <new>
struct IAllocator141A87F18
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

// The widget base that 0x14067E100 constructs.
struct sub_000000014067E100_Object
{
    virtual void Virtual00();   // 0x000000014067E360
    virtual void Virtual01();   // 0x000000014067E720
    virtual void Virtual02();   // 0x000000014067E7B0
    virtual void Update();   // 0x00000001406B2E40
    virtual void Virtual04();   // 0x00000001406B2B60
    virtual void Virtual05();   // 0x000000014005F410
    virtual void Virtual06();   // 0x00000001406677F0
    virtual void Virtual07();   // 0x0000000140667840
    virtual void Virtual08();   // 0x0000000140667B90
    virtual void Virtual09();   // 0x000000014014D2B0
    virtual void Virtual10();   // 0x000000014014D2C0
    virtual void Virtual11();   // 0x000000014067E3C0
    virtual void Virtual12();   // 0x0000000140673BA0
    virtual void Virtual13();   // 0x00000001406B2F30
    virtual void Virtual14();   // 0x00000001406B2FA0
    virtual void Virtual15();   // 0x0000000140673920
    virtual void Virtual16();   // 0x00000001401C8920
    virtual void Virtual17();   // 0x00000001400A8580
    virtual void Virtual18();   // 0x00000001401C8940
    virtual void Virtual19();   // 0x0000000140674240
    virtual void Virtual20();   // 0x00000001401C8950
    virtual void Virtual21();   // 0x00000001401C8960
    virtual void Virtual22();   // 0x0000000140174200
    char pad008[0x830 - 0x008];
    sub_000000014067E100_Object(void* pFirst, void* pSecond);   // 0x000000014067E100
    // iblis: differs the base constructor (other units call it as a free function returning the object)
};

struct Widget_14067E5E0 : sub_000000014067E100_Object
{
    int n830;   // 0x830
    int n834;   // 0x834
    int n838;   // 0x838
    int n83C;   // 0x83C
    int n840;   // 0x840
    int n844;   // 0x844
    int n848;   // 0x848
    int n84C;   // 0x84C
    int n850;   // 0x850
    int n854;   // 0x854

    Widget_14067E5E0(void* pArg1, void* pArg2)
        : sub_000000014067E100_Object(pArg1, pArg2), n830(0xFF), n834(0xFF), n838(0xFF), n83C(0xFF), n840(0), n844(0),
          n848(0xFF), n84C(0xFF), n850(0), n854(1)
    {
    }
};

// Allocates a 0x858-byte widget from the UI allocator and constructs it.
// 0x000000014067E5E0
Widget_14067E5E0* sub_000000014067E5E0(void* pUnused, void* pArg1, void* pArg2)
{
    void* pMemory = ((IAllocator141A87F18*)((char*)&g_0000000141A87F18))->Allocate(0x858, 4);
    return pMemory ? new (pMemory) Widget_14067E5E0(pArg1, pArg2) : nullptr;
}
