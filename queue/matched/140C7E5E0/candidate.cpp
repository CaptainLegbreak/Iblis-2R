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

// The widget base that 0x1405FD100 constructs.
struct sub_00000001405FD100_Object
{
    virtual void Virtual00();   // 0x0000000140C7E480
    virtual void Virtual01();   // 0x0000000140C7E7A0
    virtual void Virtual02();   // 0x0000000140C7E7C0
    virtual void Virtual03();   // 0x00000001405FDD00
    virtual void Virtual04();   // 0x00000001405FDE10
    virtual void Virtual05();   // 0x00000001405FD710
    virtual void Virtual06();   // 0x00000001405FDBC0
    virtual void Virtual07();   // 0x00000001405FDC30
    virtual void Virtual08();   // 0x00000001405F8250
    virtual void Virtual09();   // 0x0000000140122020
    virtual void Virtual10();   // 0x0000000140122030
    virtual void Virtual11();   // 0x0000000140C7E530
    virtual void Virtual12();   // 0x00000001406042F0
    virtual void Virtual13();   // 0x00000001405FDB50
    virtual void Virtual14();   // 0x0000000140063C80
    virtual void Virtual15();   // 0x0000000140604070
    virtual void Virtual16();   // 0x0000000140186500
    virtual void Virtual17();   // 0x00000001400979B0
    virtual void Virtual18();   // 0x0000000140186520
    virtual void Virtual19();   // 0x0000000140604990
    virtual void Virtual20();   // 0x0000000140186530
    virtual void Virtual21();   // 0x0000000140186540
    virtual void Virtual22();   // 0x00000001401455C0
    virtual void Virtual23();   // 0x0000000140C7E7E0
    virtual void Virtual24();   // 0x0000000140C7E6B0
    virtual void Virtual25();   // 0x0000000140C7E5E0
    virtual void Virtual26();   // 0x0000000140078600
    virtual void Virtual27();   // 0x0000000140078600
    virtual void Virtual28();   // 0x0000000140063C80
    virtual void Virtual29();   // 0x00000001405F6280
    virtual void Virtual30();   // 0x0000000140078600
    char pad008[0xA88 - 0x008];
    sub_00000001405FD100_Object(void* pFirst, void* pSecond);   // 0x00000001405FD100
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

struct Widget_140C7E5E0 : sub_00000001405FD100_Object
{
    String_00000001400376C0 tFirst;    // 0xA88
    String_00000001400376C0 tSecond;   // 0xAB0

    Widget_140C7E5E0(void* pArg1, void* pArg2) : sub_00000001405FD100_Object(pArg1, pArg2)
    {
    }
};

// Allocates a 0xAD8-byte widget from the UI allocator and constructs it.
// 0x0000000140C7E5E0
Widget_140C7E5E0* sub_0000000140C7E5E0(void* pUnused, void* pArg1, void* pArg2)
{
    void* pMemory = ((IAllocator141998D18*)((char*)&g_0000000141998D18))->Allocate(0xAD8, 4);
    return pMemory ? new (pMemory) Widget_140C7E5E0(pArg1, pArg2) : nullptr;
}
