#include <new>
struct IAllocator141998D18
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

// The widget base that 0x14060E770 constructs.
struct sub_000000014060E770_Object
{
    virtual void Virtual00();   // 0x000000014060E9D0
    virtual void Virtual01();   // 0x000000014060ED90
    virtual void Virtual02();   // 0x000000014060EE20
    virtual void Update();   // 0x0000000140643650
    virtual void Virtual04();   // 0x0000000140643370
    virtual void Virtual05();   // 0x0000000140063C80
    virtual void Virtual06();   // 0x00000001405F7EB0
    virtual void Virtual07();   // 0x00000001405F7F00
    virtual void Virtual08();   // 0x00000001405F8250
    virtual void Virtual09();   // 0x0000000140122020
    virtual void Virtual10();   // 0x0000000140122030
    virtual void Virtual11();   // 0x000000014060EA30
    virtual void Virtual12();   // 0x00000001406042F0
    virtual void Virtual13();   // 0x0000000140643740
    virtual void Virtual14();   // 0x00000001406437B0
    virtual void Virtual15();   // 0x0000000140604070
    virtual void Virtual16();   // 0x0000000140186500
    virtual void Virtual17();   // 0x00000001400979B0
    virtual void Virtual18();   // 0x0000000140186520
    virtual void Virtual19();   // 0x0000000140604990
    virtual void Virtual20();   // 0x0000000140186530
    virtual void Virtual21();   // 0x0000000140186540
    virtual void Virtual22();   // 0x00000001401455C0
    char pad008[0x830 - 0x008];
    sub_000000014060E770_Object(void* pFirst, void* pSecond);   // 0x000000014060E770
    // iblis: differs the base constructor (other units call it as a free function returning the object)
};

struct Widget_14060EC50 : sub_000000014060E770_Object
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

    Widget_14060EC50(void* pArg1, void* pArg2)
        : sub_000000014060E770_Object(pArg1, pArg2), n830(0xFF), n834(0xFF), n838(0xFF), n83C(0xFF), n840(0), n844(0),
          n848(0xFF), n84C(0xFF), n850(0), n854(1)
    {
    }
};

// Allocates a 0x858-byte widget from the UI allocator and constructs it.
// 0x000000014060EC50
Widget_14060EC50* sub_000000014060EC50(void* pUnused, void* pArg1, void* pArg2)
{
    void* pMemory = ((IAllocator141998D18*)((char*)&g_0000000141998D18))->Allocate(0x858, 4);
    return pMemory ? new (pMemory) Widget_14060EC50(pArg1, pArg2) : nullptr;
}
