#include <new>
struct IAllocator141A87F18
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18

// The widget base that 0x14067E100 constructs.
struct sub_000000014067E100_Object
{
    virtual void Virtual00();   // 0x000000014067E360
    virtual void Virtual01();   // 0x000000014067E720
    virtual void Virtual02();   // 0x000000014067E7B0
    virtual void Virtual03();   // 0x00000001406B2E40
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

// A value of four ints; value-initialised, then its last three set again by their initialisers.
struct Quad_140CB4460
{
    int n0;
    int n4 = 0;
    int n8 = 0;
    int nC = 0;
};

struct Widget_140CB4460 : sub_000000014067E100_Object
{
    bool b830 = false;          // 0x830
    void* p838 = nullptr;       // 0x838
    void* p840 = nullptr;       // 0x840
    void* p848 = nullptr;       // 0x848
    void* p850 = nullptr;       // 0x850
    void* p858 = nullptr;       // 0x858
    void* p860 = nullptr;       // 0x860
    void* p868 = nullptr;       // 0x868
    void* p870 = nullptr;       // 0x870
    void* p878 = nullptr;       // 0x878
    void* p880 = nullptr;       // 0x880
    void* p888 = nullptr;       // 0x888
    void* p890 = nullptr;       // 0x890
    Quad_140CB4460 t898{};      // 0x898
    Quad_140CB4460 t8A8{};      // 0x8A8
    int n8B8 = 2;               // 0x8B8

    Widget_140CB4460(void* pArg1, void* pArg2) : sub_000000014067E100_Object(pArg1, pArg2) {}
};

// Allocates a 0x8C0-byte widget from the UI allocator and constructs it.
// 0x0000000140CB4460
Widget_140CB4460* sub_0000000140CB4460(void* pUnused, void* pArg1, void* pArg2)
{
    void* pMemory = ((IAllocator141A87F18*)g_0000000141A87F18)->Allocate(0x8C0, 4);
    return pMemory ? new (pMemory) Widget_140CB4460(pArg1, pArg2) : nullptr;
}
