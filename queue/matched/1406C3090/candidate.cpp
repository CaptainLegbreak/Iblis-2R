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
    virtual void Virtual00();   // 0x00000001406C2F80
    virtual void Virtual01();   // 0x00000001406C31C0
    virtual void Virtual02();   // 0x000000014014D730
    virtual void Update();   // 0x00000001406B2E40
    virtual void Virtual04();   // 0x00000001406C34A0
    virtual void Virtual05();   // 0x000000014005F410
    virtual void Virtual06();   // 0x00000001406677F0
    virtual void Virtual07();   // 0x0000000140667840
    virtual void Virtual08();   // 0x0000000140667B90
    virtual void Virtual09();   // 0x000000014014D2B0
    virtual void Virtual10();   // 0x000000014014D2C0
    virtual void Virtual11();   // 0x00000001406C2FE0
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

struct Pair_1406C3090
{
    void* pFirst;
    void* pSecond;
};

struct Widget_1406C3090 : sub_000000014067E100_Object
{
    void* p830;                 // 0x830
    void* p838;                 // 0x838
    void* p840;                 // 0x840
    int n848;                   // 0x848
    int n84C;                   // 0x84C
    Pair_1406C3090 tPair;       // 0x850
    void* p860;                 // 0x860
    void* p868;                 // 0x868

    Widget_1406C3090(void* pArg1, void* pArg2)
        : sub_000000014067E100_Object(pArg1, pArg2), p830(nullptr), p838(nullptr), p840(nullptr), n848(1), n84C(2),
          tPair(), p860(nullptr), p868(nullptr)
    {
    }
};

// Allocates a 0x870-byte widget from the UI allocator and constructs it.
// 0x00000001406C3090
Widget_1406C3090* sub_00000001406C3090(void* pUnused, void* pArg1, void* pArg2)
{
    void* pMemory = ((IAllocator141A87F18*)((char*)&g_0000000141A87F18))->Allocate(0x870, 4);
    return pMemory ? new (pMemory) Widget_1406C3090(pArg1, pArg2) : nullptr;
}
