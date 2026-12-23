// Widget factory: allocates a 0x5A8-byte widget from the UI allocator and builds it on the base widget
// The 0xFF at 0x594 is one unaligned 8-byte store in the original, so it is a packed 64-bit member here.
// (0x1406732B0), with its own vtable, empty pointers and four 0xFF-defaulted values.
#include <new>
struct Allocator_140682150 { virtual void Slot0(); virtual void* Allocate(unsigned long long, unsigned long long); };
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
struct Panel_1406732B0;
Panel_1406732B0* sub_00000001406732B0(Panel_1406732B0* pThis, const char* szName, void* pOwner);   // 0x00000001406732B0
extern const char g_0000000141745C20[];   // 0x0000000141745C20

struct Base_1406BDE20
{
    const void* pVtbl;
    char unknown8[0x558 - 8];
    Base_1406BDE20(void* a, void* b) { ((void*)sub_00000001406732B0((Panel_1406732B0*)this, (const char*)a, b)); }
};

struct Pair_1406BDE20
{
    int nFirst;
    int nSecond;
    static Pair_1406BDE20 Make(int a, int b) { Pair_1406BDE20 t; t.nFirst = a; t.nSecond = b; return t; }
};

#pragma pack(push, 4)
struct Object_1406BDE20 : Base_1406BDE20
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

    Object_1406BDE20(void* a, void* b) : Base_1406BDE20(a, b)
    {
        n588 = 0xFF;
        pVtbl = g_0000000141745C20;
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

// 0x00000001406BDE20
Object_1406BDE20* sub_00000001406BDE20(void* pUnused, void* a, void* b)
{
    void* p = ((Allocator_140682150*)((char*)&g_0000000141A87F18))->Allocate(0x5A8, 4);
    return p ? new (p) Object_1406BDE20(a, b) : nullptr;
}
