#include <new>

// Allocates and constructs a 0x700-byte panel from the shared allocator: the base panel, then its settings and three
// empty text buffers (64, 32 and 16 bytes inline). Returns null when the allocation fails.
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned int nAlignment);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const char g_00000001417224A0[];         // 0x00000001417224A0

void* sub_00000001401F2DD0(void* pMemory, void* pArg1, void* pArg2);   // 0x00000001401F2DD0

template <unsigned long long N, unsigned long long C>
struct InlineText_14021F2A0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[N];

    InlineText_14021F2A0()
    {
        pData = aBuffer;
        nSize = 0;
        aBuffer[0] = 0;
        nCapacity = 0x8000000000000000ull | C;
    }
};

struct Base_14021F2A0
{
    const void* pVtbl;                          // 0x000
    char aBase[0x5E0 - 0x008];                  // 0x008

    Base_14021F2A0(void* pArg1, void* pArg2) { sub_00000001401F2DD0(this, pArg1, pArg2); }
};

struct Panel_14021F2A0 : Base_14021F2A0
{
    Panel_14021F2A0(void* pArg1, void* pArg2) : Base_14021F2A0(pArg1, pArg2) { pVtbl = g_00000001417224A0; }
};

struct Object_14021F2A0 : Panel_14021F2A0
{
    bool b5E0 = false;                          // 0x5E0
    char pad5E1[0x5F0 - 0x5E1];
    bool b5F0 = false;                          // 0x5F0
    unsigned long long n5F8 = 8;                // 0x5F8
    unsigned long long n600 = 0;                // 0x600
    unsigned long long n608 = 0;                // 0x608
    float f610 = 1.0f;                          // 0x610
    char pad614[4];
    int n618 = 0x23;                            // 0x618
    float f61C = 10.0f;                         // 0x61C
    float f620 = 4.0f;                          // 0x620
    short n624 = 0;                             // 0x624
    bool b626 = true;                           // 0x626
    unsigned long long n628 = 0;                // 0x628
    int n630 = 0x100;                           // 0x630
    int n634 = 0;                               // 0x634
    int n638 = 0;                               // 0x638
    InlineText_14021F2A0<64, 0x3F> tText640;    // 0x640
    InlineText_14021F2A0<32, 0x1F> tText698;    // 0x698
    InlineText_14021F2A0<16, 0x10> tText6D0;    // 0x6D0
    char pad6F8[0x700 - 0x6F8];

    Object_14021F2A0(void* pArg1, void* pArg2) : Panel_14021F2A0(pArg1, pArg2) {}
};
static_assert(sizeof(Object_14021F2A0) == 0x700, "size");

// 0x000000014021F2A0
Object_14021F2A0* sub_000000014021F2A0(void* pUnused, void* pArg1, void* pArg2)
{
    void* pMemory = reinterpret_cast<IAllocator*>((char*)&g_0000000141A87F18)->Alloc(0x700, 4);
    return pMemory ? new (pMemory) Object_14021F2A0(pArg1, pArg2) : nullptr;
}
