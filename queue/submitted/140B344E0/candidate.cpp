typedef struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
} CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* lpCriticalSection);

struct sub_0000000140BC7BB0_Allocator
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown18() = 0;
    virtual void Free(void* pMemory) = 0;
};

struct sub_0000000140BC7BB0_Object
{
    sub_0000000140BC7BB0_Allocator* pAllocator;
    unsigned char aUnknown08[0x70];
    void* pMemory;
    unsigned char aUnknown80[4];
    int nCount;
    unsigned char aUnknown88[0xC];
    int nState;
};

void sub_0000000140BC7C80(sub_0000000140BC7BB0_Object* pObject);   // 0x0000000140BC7C80

struct Entry_140A14C80
{
    ~Entry_140A14C80();   // 0x000000014088B2C0
    void* p00;
    void* p08;
};

struct Pool_140B344E0
{
    sub_0000000140BC7BB0_Object tObject;

    ~Pool_140B344E0()
    {
        tObject.nState = 0;
        sub_0000000140BC7C80(&tObject);
        if (tObject.pMemory != nullptr)
        {
            tObject.pAllocator->Free(tObject.pMemory);
            tObject.pMemory = nullptr;
        }
        tObject.nCount = 0;
    }
};

struct Cache_140B344E0
{
    void* p00;
    Entry_140A14C80 aEntries[4];   // 0x08
    Pool_140B344E0 tPool;          // 0x48
    CRITICAL_SECTION tLock;        // 0xE0

    ~Cache_140B344E0()
    {
        DeleteCriticalSection(&tLock);
    }
};

// Destroys the cache: deletes its lock, empties its pool, then destroys its four entries.
// 0x0000000140B344E0
void sub_0000000140B344E0(Cache_140B344E0* pCache)
{
    pCache->~Cache_140B344E0();
}
