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
    virtual void Virtual00();   // 0x00000001406536A0
    virtual void Virtual01();   // 0x00000001406538E0
    virtual void Virtual02();   // 0x00000001401224A0
    virtual void Update();   // 0x0000000140643650
    virtual void Virtual04();   // 0x0000000140653BC0
    virtual void Virtual05();   // 0x0000000140063C80
    virtual void Virtual06();   // 0x00000001405F7EB0
    virtual void Virtual07();   // 0x00000001405F7F00
    virtual void Virtual08();   // 0x00000001405F8250
    virtual void Virtual09();   // 0x0000000140122020
    virtual void Virtual10();   // 0x0000000140122030
    virtual void Virtual11();   // 0x0000000140653700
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

struct Pair_1406537B0
{
    void* pFirst;
    void* pSecond;
};

struct Widget_1406537B0 : sub_000000014060E770_Object
{
    void* p830;                 // 0x830
    void* p838;                 // 0x838
    void* p840;                 // 0x840
    int n848;                   // 0x848
    int n84C;                   // 0x84C
    Pair_1406537B0 tPair;       // 0x850
    void* p860;                 // 0x860
    void* p868;                 // 0x868

    Widget_1406537B0(void* pArg1, void* pArg2)
        : sub_000000014060E770_Object(pArg1, pArg2), p830(nullptr), p838(nullptr), p840(nullptr), n848(1), n84C(2),
          tPair(), p860(nullptr), p868(nullptr)
    {
    }
};

// Allocates a 0x870-byte widget from the UI allocator and constructs it.
// 0x00000001406537B0
Widget_1406537B0* sub_00000001406537B0(void* pUnused, void* pArg1, void* pArg2)
{
    void* pMemory = ((IAllocator141998D18*)((char*)&g_0000000141998D18))->Allocate(0x870, 4);
    return pMemory ? new (pMemory) Widget_1406537B0(pArg1, pArg2) : nullptr;
}
