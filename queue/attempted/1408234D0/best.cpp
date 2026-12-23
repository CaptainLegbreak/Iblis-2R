extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(_RTL_CRITICAL_SECTION* pSection);

typedef void* (*AllocFn_1408234D0)(IAllocator_415AEB00*, unsigned long long, unsigned long long);
static __forceinline void* Allocate(unsigned long long nSize)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(AllocFn_1408234D0**)pAllocator)[1];
    return pfnAlloc(pAllocator, nSize, 16);
}

struct Entry_1408234D0
{
    void* a[7];                             // 0x00
};

// A vector; the top bit of the capacity marks storage that isn't its own.
struct Vector_1408234D0
{
    Entry_1408234D0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Vector_1408234D0() : pData(nullptr), nSize(0) {}
    __forceinline void Reallocate(unsigned long long nNew)
    {
        Entry_1408234D0* pNew = (Entry_1408234D0*)Allocate(nNew * sizeof(Entry_1408234D0));
        Entry_1408234D0* p = pData;
        Entry_1408234D0* pEnd[1];
        pEnd[0] = p + nSize;
        Entry_1408234D0* pTo = pNew;
        while (p != pEnd[0])
        {
            pTo->a[0] = p->a[0];
            pTo->a[1] = p->a[1];
            pTo->a[2] = p->a[2];
            pTo->a[3] = p->a[3];
            pTo->a[4] = p->a[4];
            pTo->a[5] = p->a[5];
            pTo->a[6] = p->a[6];
            ++p;
            ++pTo;
        }
        if (!bNotOwned)
        {
            void* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
        pData = pNew;
        nSize = nNew;
        bNotOwned = 0;
    }
};

struct Block_1408234D0
{
    void* a[7];                             // 0x00
};

struct Queue_1408234D0
{
    unsigned char aLock[0x28];              // 0x00
    void* p28;                              // 0x28
    Block_1408234D0 t30;                    // 0x30
    Vector_1408234D0 tEntries;              // 0x68
    int nLast;                              // 0x80
    int nFirst;                             // 0x84
    int nLimit;                             // 0x88
    Block_1408234D0 t90;                    // 0x90
    Block_1408234D0 aC8[2];                 // 0xC8
    void* p138;                             // 0x138
    void* p140;                             // 0x140
    void* p148;                             // 0x148
    void* p150;                             // 0x150

    Queue_1408234D0* sub_00000001408234D0();
};

// 0x00000001408234D0
Queue_1408234D0* Queue_1408234D0::sub_00000001408234D0()
{
    InitializeCriticalSection((_RTL_CRITICAL_SECTION*)aLock);
    nLast = -1;
    tEntries.pData = nullptr;
    tEntries.nSize = 0;
    nFirst = 0;
    nLimit = 150;
    *(unsigned long long*)((char*)&tEntries + 0x10) = 150;
    tEntries.Reallocate(150);
    nFirst = 0;
    nLast = -1;
    p28 = nullptr;
    memset(&t30, 0, sizeof(t30));
    memset(&t90, 0, sizeof(t90));
    memset(aC8, 0, sizeof(aC8));
    p138 = nullptr;
    p140 = nullptr;
    p148 = nullptr;
    p150 = nullptr;
    return this;
}
