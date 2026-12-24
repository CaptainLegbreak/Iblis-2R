struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

typedef void (*FreeHook_1406FD790)(void* pMemory);
extern FreeHook_1406FD790 g_0000000141E09438;   // 0x0000000141E09438
typedef void* (*AllocHook_1406FD840)(int nSize, int nAlign, const char* pName, int nLine, const char* pFile);
extern AllocHook_1406FD840 g_0000000141E09430;   // 0x0000000141E09430

static inline void FreeMemory_1406FD840(void* pMemory)
{
    if (g_0000000141E09438)
        g_0000000141E09438(pMemory);
    else
        sub_0000000140B3AC60()->Free(pMemory);
}

static inline void* AllocMemory_1406FD840(int nSize)
{
    if (g_0000000141E09430)
        return g_0000000141E09430(nSize, 16, "", 0, "");
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    void* (*pfnAlloc)(IAllocator_415AEB00*, unsigned long long, unsigned long long) = (*(void* (***)(IAllocator_415AEB00*, unsigned long long, unsigned long long))pAllocator)[1];
    return pfnAlloc(pAllocator, (long long)nSize, 16);
}

struct IntArray_1406FD840
{
    int* pData;                             // 0x00
    int nCapacity;                          // 0x08
    int nSize;                              // 0x0C
};
void sub_00000001406FD790(IntArray_1406FD840* self, int capacity);   // 0x00000001406FD790

extern "C" long _InterlockedExchange(long volatile* pDest, long nValue);
#pragma intrinsic(_InterlockedExchange)

struct PtrArray_140713DD0
{
    void** pData;                           // 0x00
    int nCapacity;                          // 0x08
    int nSize;                              // 0x0C

    void Reserve(int nRequired)
    {
        if (nCapacity < nRequired)
        {
            FreeHook_1406FD790 pfnFree = g_0000000141E09438;
            void** pOld = pData;
            nCapacity = nRequired;
            if (pfnFree)
                pfnFree(pOld);
            else
                sub_0000000140B3AC60()->Free(pOld);
            pData = (void**)AllocMemory_1406FD840(nCapacity * 8);
        }
    }
};

struct Slot_140713DD0
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
    long long n10;                          // 0x10
    void* p18;                              // 0x18
    bool b20;                               // 0x20
    volatile long nLock;                    // 0x24

    void Init()
    {
        p00 = nullptr;
        p08 = nullptr;
        p18 = nullptr;
        n10 = -1;
        b20 = true;
        _InterlockedExchange(&nLock, 0);
    }
};

struct Table_140713DD0
{
    IntArray_1406FD840 tInts;               // 0x00
    PtrArray_140713DD0 tPtrs;               // 0x10
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    Slot_140713DD0 tSlot30;                 // 0x30
    Slot_140713DD0 tSlot58;                 // 0x58
    Slot_140713DD0 tSlot80;                 // 0x80
    Slot_140713DD0 tSlotA8;                 // 0xA8
    int nD0;                                // 0xD0

    void Init();
};

// 0x0000000140713DD0
void Table_140713DD0::Init()
{
    tInts.pData = nullptr;
    tInts.nCapacity = 0;
    tInts.nSize = 0;
    sub_00000001406FD790(&tInts, 0x80);
    FreeHook_1406FD790 pfnFree = g_0000000141E09438;
    // non-original: volatile store, keeps the original order of the statements around it
    *(decltype(tPtrs.pData) volatile*)&tPtrs.pData = nullptr;
    tPtrs.nCapacity = 0x80;
    tPtrs.nSize = 0;
    void** pOld = tPtrs.pData;
    if (pfnFree)
        pfnFree(pOld);
    else
        sub_0000000140B3AC60()->Free(pOld);
    tPtrs.pData = (void**)AllocMemory_1406FD840(tPtrs.nCapacity * 8);
    n20 = -1;
    n24 = 0;
    n28 = 0;
    tSlot80.Init();
    tSlot58.Init();
    tSlot30.Init();
    tSlotA8.Init();
    nD0 = 0;
}
