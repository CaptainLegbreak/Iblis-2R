#include <new>
#include <emmintrin.h>
void sub_00000001406DBE90(void* pList);   // 0x00000001406DBE90
void sub_00000001406DB060(void* pObject);   // 0x00000001406DB060

struct Pair_1406DB100
{
    void* p00;                                  // 0x00
    void* p08;                                  // 0x08
    void* p10;                                  // 0x10
    void* p18;                                  // 0x18

    Pair_1406DB100() : p00(nullptr), p08(nullptr), p10(nullptr), p18(nullptr) {}
};

struct Table_1406DB100
{
    Pair_1406DB100 aSlots[3];                   // 0x00
    unsigned long long nMask;                   // 0x60
    Table_1406DB100* pFirst;                    // 0x68
    Table_1406DB100* pLast;                     // 0x70
    unsigned long long nCount;                  // 0x78
    unsigned int nUnknown80;                    // 0x80
    unsigned int nUnknown84;                    // 0x84

    Table_1406DB100()
        : nMask(0xFFFFF), pFirst(this), pLast(this), nCount(0), nUnknown80(0), nUnknown84(0)
    {
    }

};

struct List_1406DB100
{
    void* pFirst;                               // 0x00
    void* pLast;                                // 0x08
    void* pEnd;                                 // 0x10

    List_1406DB100()
        : pFirst(nullptr), pLast(nullptr), pEnd(nullptr)
    {
    }

};

struct Value_1406DB100
{
    virtual ~Value_1406DB100();
};

struct Registry_1406DB100
{
    Table_1406DB100 tTable;                     // 0x00
    List_1406DB100 tList;                       // 0x88
    unsigned char aValue[0x40];                 // 0xA0
    bool bHasValue;                             // 0xE0

    Registry_1406DB100()
        : bHasValue(false)
    {
    }

};

// Returns the registry, built on first use and torn down at exit.

extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pGuard);   // 0x000000014156E2CC

// non-original: the guard of a function-local static, spelled out as the compiler writes it. The plain static was tried and
// isn't equal: its constructor only stores constants, so the compiler puts the finished object in the image data, where the original
// stores them on the first call.
// The footer stands in a namespace here, because under both plain names the compiler takes the block behind the guard for
// one that hardly ever runs and moves it to the end. The object's destructor runs from the function handed to atexit, 0x00000001415B95D0,
// which only stands here by its address and is matched as a function of its own.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x000000014156E26C
}
extern "C" int atexit(void (*pfn)());   // 0x000000014156E12C
void sub_00000001415B95D0();   // 0x00000001415B95D0
typedef __declspec(align(16)) Registry_1406DB100 Aligned_1406DB100;
extern Aligned_1406DB100 g_00000001420648D0;   // 0x00000001420648D0
extern int g_00000001420649B8;   // 0x00000001420649B8

// 0x00000001406DB100
Registry_1406DB100* sub_00000001406DB100()
{
    if (g_00000001420649B8 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_00000001420649B8);
        if (g_00000001420649B8 == -1)
        {
            new (&g_00000001420648D0) Registry_1406DB100();
            atexit(sub_00000001415B95D0);
            crt::_Init_thread_footer(&g_00000001420649B8);
        }
    }
    return &g_00000001420648D0;
}
