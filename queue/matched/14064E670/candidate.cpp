// Widget factory: allocates a 0x5A8-byte widget from the UI allocator and builds it on the base widget
// The 0xFF at 0x594 is one unaligned 8-byte store in the original, so it is a packed 64-bit member here.
// (0x140603A00), with its own vtable, empty pointers and four 0xFF-defaulted values.
#include <new>
struct Allocator_1406127A0 { virtual void Slot0(); virtual void* Allocate(unsigned long long, unsigned long long); };
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
struct Panel_140603A00;
Panel_140603A00* sub_0000000140603A00(Panel_140603A00* pThis, const char* szName, void* pOwner);   // 0x0000000140603A00
extern const char g_0000000141659048[];   // 0x0000000141659048

struct Base_14064E670
{
    const void* pVtbl;
    char unknown8[0x558 - 8];
    Base_14064E670(void* a, void* b) { ((void*)sub_0000000140603A00((Panel_140603A00*)this, (const char*)a, b)); }
};

struct Pair_14064E670
{
    int nFirst;
    int nSecond;
    static Pair_14064E670 Make(int a, int b) { Pair_14064E670 t; t.nFirst = a; t.nSecond = b; return t; }
};

#pragma pack(push, 4)
struct Object_14064E670 : Base_14064E670
{
    void* p558;                             // 0x558
    void* p560;                             // 0x560
    void* p568;                             // 0x568
    bool b570;                              // 0x570
    char _unk0x571[7];
    void* p578;                             // 0x578
    void* p580;                             // 0x580
    int n588;                               // 0x588
    int n58C;                               // 0x58C
    int n590;                               // 0x590
    long long n594;                         // 0x594 (packed)
    int n59C;                               // 0x59C
    bool b5A0;                              // 0x5A0

    Object_14064E670(void* a, void* b) : Base_14064E670(a, b)
    {
        n588 = 0xFF;
        pVtbl = g_0000000141659048;
        p558 = nullptr;
        p560 = nullptr;
        p568 = nullptr;
        p578 = nullptr;
        p580 = nullptr;
        n59C = 0;
        b570 = true;
        n58C = 0xFF;
        n590 = 0xFF;
        n594 = 0xFF;
        b5A0 = true;
    }
};

#pragma pack(pop)

// 0x000000014064E670
Object_14064E670* sub_000000014064E670(void* pUnused, void* a, void* b)
{
    void* p = ((Allocator_1406127A0*)((char*)&g_0000000141998D18))->Allocate(0x5A8, 4);
    return p ? new (p) Object_14064E670(a, b) : nullptr;
}
