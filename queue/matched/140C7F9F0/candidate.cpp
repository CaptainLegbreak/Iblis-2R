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
    virtual void Virtual00();   // 0x0000000140C7F890
    virtual void Virtual01();   // 0x0000000140C7FB30
    virtual void Virtual02();   // 0x00000001401224A0
    virtual void Update();   // 0x0000000140643650
    virtual void Virtual04();   // 0x0000000140643370
    virtual void Virtual05();   // 0x0000000140063C80
    virtual void Virtual06();   // 0x00000001405F7EB0
    virtual void Virtual07();   // 0x00000001405F7F00
    virtual void Virtual08();   // 0x00000001405F8250
    virtual void Virtual09();   // 0x0000000140122020
    virtual void Virtual10();   // 0x0000000140122030
    virtual void Virtual11();   // 0x0000000140C7F940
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
    virtual void Virtual23();   // 0x0000000140C7FAC0
    virtual void Virtual24();   // 0x0000000140C7F9F0
    virtual void Virtual25();   // 0x0000000140078600
    virtual void Virtual26();   // 0x0000000140078600
    virtual void Virtual27();   // 0x0000000140063C80
    virtual void Virtual28();   // 0x00000001405F6280
    virtual void Virtual29();   // 0x0000000140078600
    char pad008[0x830 - 0x008];
    sub_000000014060E770_Object(void* pFirst, void* pSecond);   // 0x000000014060E770
    // iblis: differs the base constructor (other units call it as a free function returning the object)
};

// A string with a 16-byte inline buffer; the capacity's top bit marks storage it doesn't own.
struct String_00000001400376C0
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
    unsigned long long nCapacity;   // 0x10
    char aInline[0x10];         // 0x18

    String_00000001400376C0()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000FULL;
        *pData = 0;
    }
};

struct Widget_140C7F9F0 : sub_000000014060E770_Object
{
    String_00000001400376C0 tFirst;    // 0x830
    String_00000001400376C0 tSecond;   // 0x858

    Widget_140C7F9F0(void* pArg1, void* pArg2) : sub_000000014060E770_Object(pArg1, pArg2)
    {
    }
};

// Allocates a 0x890-byte widget from the UI allocator and constructs it.
// 0x0000000140C7F9F0
Widget_140C7F9F0* sub_0000000140C7F9F0(void* pUnused, void* pArg1, void* pArg2)
{
    void* pMemory = ((IAllocator141998D18*)((char*)&g_0000000141998D18))->Allocate(0x890, 4);
    return pMemory ? new (pMemory) Widget_140C7F9F0(pArg1, pArg2) : nullptr;
}
