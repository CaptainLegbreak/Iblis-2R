extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// Constructs a hashing stream object: two growing arrays, two empty lists, zeroed totals, a lock, a short string and an MD5
// state at its start values.
struct Array_1400E4190;
struct Array_140B31FB0;
struct Adapter_140B2F040;
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(_RTL_CRITICAL_SECTION* pSection);
Adapter_140B2F040* sub_0000000140B2F040();   // 0x0000000140B2F040
void sub_00000001400E4190(Array_1400E4190* pArray, unsigned int nMinCapacity);   // 0x00000001400E4190
void sub_0000000140B31FB0(Array_140B31FB0* pArray, unsigned int nMinCapacity);   // 0x0000000140B31FB0

struct Bytes_140B544C0
{
    Adapter_140B2F040* pAllocator;         // 0x00
    void* pData;                            // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14

    __forceinline Bytes_140B544C0() : pAllocator(sub_0000000140B2F040()), pData(nullptr), nSize(0), nCapacity(0)
    {
        sub_00000001400E4190((Array_1400E4190*)this, 0);
    }
};
struct Pointers_140B544C0
{
    Adapter_140B2F040* pAllocator;         // 0x00
    void* pData;                            // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14

    __forceinline Pointers_140B544C0() : pAllocator(sub_0000000140B2F040()), pData(nullptr), nSize(0), nCapacity(0)
    {
        sub_0000000140B31FB0((Array_140B31FB0*)this, 0);
    }
};
struct List_140B544C0
{
    List_140B544C0* pNext;                  // 0x00
    List_140B544C0* pPrev;                  // 0x08

    __forceinline List_140B544C0() { pNext = this; pPrev = this; }
};
struct Pair_140B544C0 { unsigned long long a[2]; };
extern const Pair_140B544C0 g_00000001416A74E8;   // 0x00000001416A74E8
struct Totals_140B544C0
{
    unsigned long long a00[2];
    unsigned long long a10[2];
    unsigned long long a20[2];
    unsigned long long a30[2];
};
struct Pool_140B544C0
{
    Adapter_140B2F040* pAllocator;         // 0x00
    int nBlock;                             // 0x08
    int nFirst;                             // 0x0C
    int nAlign;                             // 0x10
    List_140B544C0 tUsed;                   // 0x18
    List_140B544C0 tFree;                   // 0x28

    __forceinline Pool_140B544C0(int nBlock_, int nFirst_, int nAlign_) : pAllocator(sub_0000000140B2F040()), nBlock(nBlock_)
    {
        nFirst = nFirst_;
        nAlign = nAlign_;
    }
};
struct Lock_140B544C0
{
    char a[0x28];
};
struct Text_140B544C0
{
    unsigned long long nAllocator;          // 0x00: the allocator, with bit 0 set while the text is inline
    char aInline[0x18];                     // 0x08

    __forceinline Text_140B544C0()
    {
        const unsigned long long n = (unsigned long long)sub_0000000140B2F040() | 1; _ReadWriteBarrier();   // non-original: keeps the store order of the original
        aInline[0] = 0;
        nAllocator = n;
        aInline[0x17] = 0x17;
    }
};
struct Md5_140B544C0
{
    unsigned long long nBits;               // 0x00
    unsigned int aState[4];                 // 0x08
    unsigned int n18;                       // 0x18
};
struct Stream_140B544C0
{
    Bytes_140B544C0 tBytes;                 // 0x000
    Pointers_140B544C0 tPointers;           // 0x018
    Pool_140B544C0 tPool;                   // 0x030
    Totals_140B544C0 tTotals;               // 0x068
    void* pA8;                              // 0x0A8
    void* pB0;                              // 0x0B0
    void* pB8;                              // 0x0B8
    int nC0;                                // 0x0C0
    int nC4;                                // 0x0C4
    Lock_140B544C0 tLock;                   // 0x0C8
    void* pF0;                              // 0x0F0
    Pair_140B544C0 tF8;                     // 0x0F8
    bool b108;                              // 0x108
    unsigned int a10C[4];                   // 0x10C
    Text_140B544C0 tText;                   // 0x120
    int n140;                               // 0x140
    void* p148;                             // 0x148
    int n150;                               // 0x150
    void* p158;                             // 0x158
    void* p160;                             // 0x160
    bool b168;                              // 0x168
    int n16C;                               // 0x16C
    int n170;                               // 0x170
    short n174;                             // 0x174
    int n178;                               // 0x178
    short n17C;                             // 0x17C
    void* p180;                             // 0x180
    void* p188;                             // 0x188
    Md5_140B544C0 tMd5;                     // 0x190

    Stream_140B544C0();
};
// 0x0000000140B544C0
Stream_140B544C0::Stream_140B544C0()
    : tPool(0x20, 4, 8), tTotals(), pA8(nullptr), pB0(nullptr), pB8(nullptr), nC0(0), nC4(1), pF0(nullptr),
      tF8(g_00000001416A74E8), b108(false), a10C(), n140(0), p148(nullptr), n150(0), p158(nullptr), p160(nullptr), b168(false), n16C(0), n170(0),
      n174(0), n178(0), n17C(0), p180(nullptr), p188(nullptr)
{
    tMd5.aState[0] = 0x67452301;
    tMd5.aState[1] = 0xEFCDAB89;
    tMd5.aState[2] = 0x98BADCFE;
    tMd5.aState[3] = 0x10325476;
    tMd5.n18 = 0;
    tMd5.nBits = 0;
    InitializeCriticalSection((_RTL_CRITICAL_SECTION*)&tLock);
}
