#include <new>
#include <emmintrin.h>
void sub_000000014066C260(void* pList);   // 0x000000014066C260
void sub_000000014066B430(void* pObject);   // 0x000000014066B430

struct Pair_14066B4D0
{
    void* p00;                                  // 0x00
    void* p08;                                  // 0x08
    void* p10;                                  // 0x10
    void* p18;                                  // 0x18

    Pair_14066B4D0() : p00(nullptr), p08(nullptr), p10(nullptr), p18(nullptr) {}
};

struct Table_14066B4D0
{
    Pair_14066B4D0 aSlots[3];                   // 0x00
    unsigned long long nMask;                   // 0x60
    Table_14066B4D0* pFirst;                    // 0x68
    Table_14066B4D0* pLast;                     // 0x70
    unsigned long long nCount;                  // 0x78
    unsigned int nUnknown80;                    // 0x80
    unsigned int nUnknown84;                    // 0x84

    Table_14066B4D0()
        : nMask(0xFFFFF), pFirst(this), pLast(this), nCount(0), nUnknown80(0), nUnknown84(0)
    {
    }

};

struct List_14066B4D0
{
    void* pFirst;                               // 0x00
    void* pLast;                                // 0x08
    void* pEnd;                                 // 0x10

    List_14066B4D0()
        : pFirst(nullptr), pLast(nullptr), pEnd(nullptr)
    {
    }

};

struct Value_14066B4D0
{
    virtual ~Value_14066B4D0();
};

struct Registry_14066B4D0
{
    Table_14066B4D0 tTable;                     // 0x00
    List_14066B4D0 tList;                       // 0x88
    unsigned char aValue[0x40];                 // 0xA0
    bool bHasValue;                             // 0xE0

    Registry_14066B4D0()
        : bHasValue(false)
    {
    }

};

// Returns the registry, built on first use and torn down at exit.

extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pGuard);   // 0x00000001414DFC8C

// non-original: the guard of a function-local static, spelled out as the compiler writes it. The plain static was tried and
// isn't equal: its constructor only stores constants, so the compiler puts the finished object in the image data, where the original
// stores them on the first call.
// The footer stands in a namespace here, because under both plain names the compiler takes the block behind the guard for
// one that hardly ever runs and moves it to the end. The object's destructor runs from the function handed to atexit, 0x000000014152AE60,
// which only stands here by its address and is matched as a function of its own.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x00000001414DFC2C
}
extern "C" int atexit(void (*pfn)());   // 0x00000001414DFAEC
void sub_000000014152AE60();   // 0x000000014152AE60
typedef __declspec(align(16)) Registry_14066B4D0 Aligned_14066B4D0;
extern Aligned_14066B4D0 g_0000000141F75300;   // 0x0000000141F75300
extern int g_0000000141F753E8;   // 0x0000000141F753E8

// 0x000000014066B4D0
Registry_14066B4D0* sub_000000014066B4D0()
{
    if (g_0000000141F753E8 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141F753E8);
        if (g_0000000141F753E8 == -1)
        {
            new (&g_0000000141F75300) Registry_14066B4D0();
            atexit(sub_000000014152AE60);
            crt::_Init_thread_footer(&g_0000000141F753E8);
        }
    }
    return &g_0000000141F75300;
}
