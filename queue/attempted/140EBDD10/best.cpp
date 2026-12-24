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

struct Array_140775090
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
bool sub_0000000140775090(Array_140775090* pArray, unsigned int nCount);   // 0x0000000140775090

struct Pool_140EC3020 { char aData[0x4C0]; };
Pool_140EC3020* sub_0000000140EC3020(Pool_140EC3020* pThis);   // 0x0000000140EC3020
struct Pool_140EC2E60
{
    char aData[0x3358];
    Pool_140EC2E60();   // 0x0000000140EC2E60
};
struct Pool_140E7AA70 { char aData[0xBC8]; };
Pool_140E7AA70* sub_0000000140E7AA70(Pool_140E7AA70* pThis);   // 0x0000000140E7AA70
struct Pool_140E7A8C0 { char aData[0x3C0]; };
Pool_140E7A8C0* sub_0000000140E7A8C0(Pool_140E7A8C0* pThis);   // 0x0000000140E7A8C0

struct Lock_140EBDD10
{
    _RTL_CRITICAL_SECTION tSection;
    __forceinline Lock_140EBDD10() { InitializeCriticalSectionAndSpinCount(&tSection, 0x20); }
};

struct Slots_140EBDD10 : Array_140775090
{
    __forceinline void Clear()
    {
        memset(pData, 0, (unsigned long long)nSize * 8);
    }
    __forceinline void Resize(unsigned int nCount)
    {
        if (sub_0000000140775090(this, nCount))
        {
            nSize = nCount;
            Clear();
        }
    }
    __forceinline Slots_140EBDD10()
    {
        pData = nullptr;
        nSize = 0;
        nCapacity = 0;
        Resize(0x80);
    }
};

struct PoolA_140EBDD10 : Pool_140EC3020 { __forceinline PoolA_140EBDD10() { sub_0000000140EC3020(this); } };
struct PoolC_140EBDD10 : Pool_140E7AA70 { __forceinline PoolC_140EBDD10() { sub_0000000140E7AA70(this); } };
struct PoolD_140EBDD10 : Pool_140E7A8C0 { __forceinline PoolD_140EBDD10() { sub_0000000140E7A8C0(this); } };

template <class T>
struct Locked_140EBDD10
{
    Lock_140EBDD10 tLock;
    T tPool;
    Slots_140EBDD10 tSlots;
};

struct Pools_140EBDD10
{
    Locked_140EBDD10<PoolA_140EBDD10> tFirst;       // 0x0000
    Locked_140EBDD10<Pool_140EC2E60> tSecond;       // 0x04F8
    Locked_140EBDD10<PoolC_140EBDD10> tThird;       // 0x3888
    Locked_140EBDD10<PoolD_140EBDD10> tFourth;      // 0x4488

    Pools_140EBDD10();
};
static_assert(sizeof(Pools_140EBDD10) == 0x4880, "size");

// 0x0000000140EBDD10
Pools_140EBDD10::Pools_140EBDD10()
{
}
