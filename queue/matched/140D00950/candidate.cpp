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

// The widget base that 0x14066CA40 constructs.
struct sub_000000014066CA40_Object
{
    virtual void Virtual00();   // 0x0000000140D007F0
    virtual void Virtual01();   // 0x0000000140D00B10
    virtual void Virtual02();   // 0x0000000140D00B30
    virtual void Virtual03();   // 0x000000014066D640
    virtual void Virtual04();   // 0x000000014066D750
    virtual void Virtual05();   // 0x000000014066D050
    virtual void Virtual06();   // 0x000000014066D500
    virtual void Virtual07();   // 0x000000014066D570
    virtual void Virtual08();   // 0x0000000140667B90
    virtual void Virtual09();   // 0x000000014014D2B0
    virtual void Virtual10();   // 0x000000014014D2C0
    virtual void Virtual11();   // 0x0000000140D008A0
    virtual void Virtual12();   // 0x0000000140673BA0
    virtual void Virtual13();   // 0x000000014066D490
    virtual void Virtual14();   // 0x000000014005F410
    virtual void Virtual15();   // 0x0000000140673920
    virtual void Virtual16();   // 0x00000001401C8920
    virtual void Virtual17();   // 0x00000001400A8580
    virtual void Virtual18();   // 0x00000001401C8940
    virtual void Virtual19();   // 0x0000000140674240
    virtual void Virtual20();   // 0x00000001401C8950
    virtual void Virtual21();   // 0x00000001401C8960
    virtual void Virtual22();   // 0x0000000140174200
    virtual void Virtual23();   // 0x0000000140D00B50
    virtual void Virtual24();   // 0x0000000140D00A20
    virtual void Virtual25();   // 0x0000000140D00950
    virtual void Virtual26();   // 0x0000000140087430
    virtual void Virtual27();   // 0x0000000140087430
    virtual void Virtual28();   // 0x000000014005F410
    virtual void Virtual29();   // 0x0000000140665BC0
    virtual void Virtual30();   // 0x0000000140087430
    char pad008[0xA88 - 0x008];
    sub_000000014066CA40_Object(void* pFirst, void* pSecond);   // 0x000000014066CA40
    // iblis: differs the base constructor (other units call it as a free function returning the object)
};

// A string with a 16-byte inline buffer; the capacity's top bit marks storage it doesn't own.
struct String_0000000140037770
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
    unsigned long long nCapacity;   // 0x10
    char aInline[0x10];         // 0x18

    String_0000000140037770()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000FULL;
        *pData = 0;
    }
};

struct Widget_140D00950 : sub_000000014066CA40_Object
{
    String_0000000140037770 tFirst;    // 0xA88
    String_0000000140037770 tSecond;   // 0xAB0

    Widget_140D00950(void* pArg1, void* pArg2) : sub_000000014066CA40_Object(pArg1, pArg2)
    {
    }
};

// Allocates a 0xAD8-byte widget from the UI allocator and constructs it.
// 0x0000000140D00950
Widget_140D00950* sub_0000000140D00950(void* pUnused, void* pArg1, void* pArg2)
{
    void* pMemory = ((IAllocator141A87F18*)((char*)&g_0000000141A87F18))->Allocate(0xAD8, 4);
    return pMemory ? new (pMemory) Widget_140D00950(pArg1, pArg2) : nullptr;
}
