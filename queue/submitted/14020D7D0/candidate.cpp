#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// The stats of a list; the top bit marks storage that isn't its own.
struct ArrayBase
{
};
struct Array : ArrayBase
{
    void* data;                             // 0x00
    unsigned long long count;               // 0x08
    unsigned long long capacity : 63;       // 0x10
    unsigned long long bInline : 1;

    Array() : data(nullptr), count(0), capacity(0), bInline(0) {}
    ~Array()
    {
        if (!bInline)
            sub_0000000140B3AC60()->Free(data);
    }
    Array& operator=(const Array& other);
};

struct Bounds
{
    void* p00;
    unsigned long long n08, n10;
};

struct Stats48
{
    Bounds bounds = {};                     // 0x00
    int field60 = 0;                        // 0x18
};

// A list node.
struct Pair
{
    void* p0;
    void* p8;
    Pair() : p0(nullptr), p8(nullptr) {}
};

struct StatListStrc_14020D7D0
{
    void* unit = nullptr;                   // 0x00
    int a, b;                               // 0x08
    int c, d, e;                            // 0x10
    int f;                                  // 0x1C
    int g;                                  // 0x20
    float h;                                // 0x24
    int i, j;                               // 0x28
    Array stats;                            // 0x30
    Stats48 m48;                            // 0x48
    unsigned long long f68 = 0;
    Pair f70;                               // 0x70
    unsigned long long f80, f88;            // 0x80

    StatListStrc_14020D7D0& operator=(const StatListStrc_14020D7D0& other);   // 0x000000014020D930
};

struct sub_0000000140B4D810_Object;
extern sub_0000000140B4D810_Object g_0000000141D25A00;   // 0x0000000141D25A00
// iblis: differs the pool under the type that the allocator 0x140B4DC60 takes
struct Lock;
extern Lock g_0000000141D25A98;   // 0x0000000141D25A98
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(void*);
void* sub_0000000140B4DC60(sub_0000000140B4D810_Object* pPool);   // 0x0000000140B4DC60

// The image stores the temporary with aligned moves and the pool block with unaligned ones; the wrapper says so.
struct alignas(16) Aligned
{
    StatListStrc_14020D7D0 tList;
};

// Allocates a stat list from its pool, resets it and sets its flags, owner and state.
// 0x000000014020D7D0
StatListStrc_14020D7D0* sub_000000014020D7D0(int nArg1, int nArg2, int nArg3, int nArg4)
{
    AcquireSRWLockExclusive(&g_0000000141D25A98);
    void* pMemory = sub_0000000140B4DC60(&g_0000000141D25A00);
    ReleaseSRWLockExclusive(&g_0000000141D25A98);
    StatListStrc_14020D7D0* pList = new (pMemory) StatListStrc_14020D7D0();
    *pList = Aligned{}.tList;
    pList->a = nArg3;
    pList->b = nArg4;
    pList->f = nArg1;
    pList->h = (float)nArg2;
    pList->c = -1;
    pList->d = -1;
    pList->e = -1;
    return pList;
}
