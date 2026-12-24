#include <new>
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0

struct D2BucketNode { D2BucketNode* pNext; };
struct D2BucketTable { unsigned long long nBucketCount; D2BucketNode** pBuckets; };
void Member_140079D20(D2BucketTable* pTable); // 0x0000000140085E30

struct Buffer_140544FD0
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;                    // negative: not owned

    __forceinline Buffer_140544FD0() : pData(0), nSize(0), nCapacity(0) {}
};

struct String48_140544FD0
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;                    // top bit: pData is the local buffer
    char aBuffer[48];

    __forceinline String48_140544FD0() { pData = aBuffer; nCapacity = (long long)0x800000000000002Full; nSize = 0; *pData = 0; }
};

struct Table_140544FD0
{
    D2BucketTable tBuckets;
    unsigned long long nCount;
    float fMaxLoad;

    __forceinline Table_140544FD0() { tBuckets.nBucketCount = 8; nCount = 0; tBuckets.pBuckets = 0; fMaxLoad = 1.0f; }
};

struct Settings_140544FD0
{
    Buffer_140544FD0 tBuffer;               // 0x00
    char _unk0x18[0x44];                    // 0x18
    float f5C = 1.0f;                       // 0x5C
    float f60 = 1.0f;                       // 0x60
    float f64 = 0.7f;                       // 0x64
    String48_140544FD0 sName;               // 0x68
    Table_140544FD0 tTable;                 // 0xB0

    __forceinline Settings_140544FD0() { }

};

// The function-local settings instance.

extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pGuard);   // 0x000000014156E2CC

// non-original: the guard of a function-local static, spelled out as the compiler writes it. The plain static was tried and
// isn't equal: its constructor only stores constants, so the compiler puts the finished object in the image data, where the original
// stores them on the first call.
// The footer stands in a namespace here, because under both plain names the compiler takes the block behind the guard for
// one that hardly ever runs and moves it to the end. The object's destructor runs from the function handed to atexit, 0x00000001415B48B0,
// which only stands here by its address and is matched as a function of its own.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x000000014156E26C
}
extern "C" int atexit(void (*pfn)());   // 0x000000014156E12C
void sub_00000001415B48B0();   // 0x00000001415B48B0
typedef __declspec(align(16)) Settings_140544FD0 Aligned_140544FD0;
extern Aligned_140544FD0 g_0000000141F96740;   // 0x0000000141F96740
extern int g_0000000141F96730;   // 0x0000000141F96730

// 0x0000000140544FD0
Settings_140544FD0* sub_0000000140544FD0()
{
    if (g_0000000141F96730 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141F96730);
        if (g_0000000141F96730 == -1)
        {
            new (&g_0000000141F96740) Settings_140544FD0();
            atexit(sub_00000001415B48B0);
            crt::_Init_thread_footer(&g_0000000141F96730);
        }
    }
    return &g_0000000141F96740;
}
