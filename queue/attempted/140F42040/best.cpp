// Constructs four locked pools, each with a lookup array of 128 cleared slots.
struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
};
extern "C" __declspec(dllimport) int __stdcall InitializeCriticalSectionAndSpinCount(_RTL_CRITICAL_SECTION* pSection, unsigned long nSpinCount);
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);

struct Array_1407E61B0
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
bool sub_00000001407E61B0(Array_1407E61B0* pArray, unsigned int nCount);   // 0x00000001407E61B0

struct Pool_140F47350 { char aData[0x4C0]; };
Pool_140F47350* sub_0000000140F47350(Pool_140F47350* pThis);   // 0x0000000140F47350
struct Pool_140F47190
{
    char aData[0x3358];
    Pool_140F47190();   // 0x0000000140F47190
};
struct Pool_140EFEDA0 { char aData[0xBC8]; };
Pool_140EFEDA0* sub_0000000140EFEDA0(Pool_140EFEDA0* pThis);   // 0x0000000140EFEDA0
struct Pool_140EFEBF0 { char aData[0x3C0]; };
Pool_140EFEBF0* sub_0000000140EFEBF0(Pool_140EFEBF0* pThis);   // 0x0000000140EFEBF0

struct Lock_140F42040
{
    _RTL_CRITICAL_SECTION tSection;
    __forceinline Lock_140F42040() { InitializeCriticalSectionAndSpinCount(&tSection, 0x20); }
};

struct Slots_140F42040 : Array_1407E61B0
{
    __forceinline void Clear()
    {
        memset(pData, 0, (unsigned long long)nSize * 8);
    }
    __forceinline void Resize(unsigned int nCount)
    {
        if (sub_00000001407E61B0(this, nCount))
        {
            nSize = nCount;
            Clear();
        }
    }
    __forceinline Slots_140F42040()
    {
        pData = nullptr;
        nSize = 0;
        nCapacity = 0;
        Resize(0x80);
    }
};

struct PoolA_140F42040 : Pool_140F47350 { __forceinline PoolA_140F42040() { sub_0000000140F47350(this); } };
struct PoolC_140F42040 : Pool_140EFEDA0 { __forceinline PoolC_140F42040() { sub_0000000140EFEDA0(this); } };
struct PoolD_140F42040 : Pool_140EFEBF0 { __forceinline PoolD_140F42040() { sub_0000000140EFEBF0(this); } };

template <class T>
struct Locked_140F42040
{
    Lock_140F42040 tLock;
    T tPool;
    Slots_140F42040 tSlots;
};

struct Pools_140F42040
{
    Locked_140F42040<PoolA_140F42040> tFirst;       // 0x0000
    Locked_140F42040<Pool_140F47190> tSecond;       // 0x04F8
    Locked_140F42040<PoolC_140F42040> tThird;       // 0x3888
    Locked_140F42040<PoolD_140F42040> tFourth;      // 0x4488

    Pools_140F42040();
};
static_assert(sizeof(Pools_140F42040) == 0x4880, "size");

// 0x0000000140F42040
Pools_140F42040::Pools_140F42040()
{
}
