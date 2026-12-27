#include <new>
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60

struct D2BucketNode { D2BucketNode* pNext; };
struct D2BucketTable { unsigned long long nBucketCount; D2BucketNode** pBuckets; };
void Member_14006EFD0(D2BucketTable* pTable); // 0x0000000140077120

struct Buffer_1404D6780
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;                    // negative: not owned

    __forceinline Buffer_1404D6780() : pData(0), nSize(0), nCapacity(0) {}
};

struct String48_1404D6780
{
    char* pData;
    unsigned long long nSize;
    long long nCapacity;                    // top bit: pData is the local buffer
    char aBuffer[48];

    __forceinline String48_1404D6780() { pData = aBuffer; nCapacity = (long long)0x800000000000002Full; nSize = 0; *pData = 0; }
};

struct Table_1404D6780
{
    D2BucketTable tBuckets;
    unsigned long long nCount;
    float fMaxLoad;

    __forceinline Table_1404D6780() { tBuckets.nBucketCount = 8; nCount = 0; tBuckets.pBuckets = 0; fMaxLoad = 1.0f; }
};

struct Settings_1404D6780
{
    Buffer_1404D6780 tBuffer;               // 0x00
    char _unk0x18[0x44];                    // 0x18
    float f5C = 1.0f;                       // 0x5C
    float f60 = 1.0f;                       // 0x60
    float f64 = 0.7f;                       // 0x64
    String48_1404D6780 sName;               // 0x68
    Table_1404D6780 tTable;                 // 0xB0

    __forceinline Settings_1404D6780() { }

};

// The function-local settings instance.

extern "C" __declspec(thread) int _Init_thread_epoch;
extern "C" void _Init_thread_header(int* pGuard);   // 0x00000001414DFC8C

// non-original: the guard of a function-local static, spelled out as the compiler writes it. The plain static was tried and
// isn't equal: its constructor only stores constants, so the compiler puts the finished object in the image data, where the original
// stores them on the first call.
// The footer stands in a namespace here, because under both plain names the compiler takes the block behind the guard for
// one that hardly ever runs and moves it to the end. The object's destructor runs from the function handed to atexit, 0x0000000141526130,
// which only stands here by its address and is matched as a function of its own.
namespace crt
{
void _Init_thread_footer(int* pGuard);   // 0x00000001414DFC2C
}
extern "C" int atexit(void (*pfn)());   // 0x00000001414DFAEC
void sub_0000000141526130();   // 0x0000000141526130
typedef __declspec(align(16)) Settings_1404D6780 Aligned_1404D6780;
extern Aligned_1404D6780 g_0000000141EA7330;   // 0x0000000141EA7330
// iblis: differs the same objects under the type names this unit uses
extern int g_0000000141EA7320;   // 0x0000000141EA7320

// 0x00000001404D6780
Settings_1404D6780* sub_00000001404D6780()
{
    if (g_0000000141EA7320 > _Init_thread_epoch)
    {
        _Init_thread_header(&g_0000000141EA7320);
        if (g_0000000141EA7320 == -1)
        {
            new (&g_0000000141EA7330) Settings_1404D6780();
            atexit(sub_0000000141526130);
            crt::_Init_thread_footer(&g_0000000141EA7320);
        }
    }
    return &g_0000000141EA7330;
}
