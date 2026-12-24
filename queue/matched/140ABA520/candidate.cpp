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

struct sub_0000000140B4D810_Allocator
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown18() = 0;
    virtual void Free(void* pMemory) = 0;
};

struct sub_0000000140B4D810_Object
{
    sub_0000000140B4D810_Allocator* pAllocator;
    unsigned char aUnknown08[0x70];
    void* pMemory;
    unsigned char aUnknown80[4];
    int nCount;
    unsigned char aUnknown88[0xC];
    int nState;
};

void sub_0000000140B4D8E0(sub_0000000140B4D810_Object* pObject);   // 0x0000000140B4D8E0

struct Entry_1409A2070
{
    ~Entry_1409A2070();   // 0x0000000140819EC0
    void* p00;
    void* p08;
};

struct Pool_140ABA520
{
    sub_0000000140B4D810_Object tObject;

    ~Pool_140ABA520()
    {
        tObject.nState = 0;
        sub_0000000140B4D8E0(&tObject);
        if (tObject.pMemory != nullptr)
        {
            tObject.pAllocator->Free(tObject.pMemory);
            tObject.pMemory = nullptr;
        }
        tObject.nCount = 0;
    }
};

struct Cache_140ABA520
{
    void* p00;
    Entry_1409A2070 aEntries[4];   // 0x08
    Pool_140ABA520 tPool;          // 0x48
    CRITICAL_SECTION tLock;        // 0xE0

    ~Cache_140ABA520()
    {
        DeleteCriticalSection(&tLock);
    }
};

// Destroys the cache: deletes its lock, empties its pool, then destroys its four entries.
// 0x0000000140ABA520
void sub_0000000140ABA520(Cache_140ABA520* pCache)
{
    pCache->~Cache_140ABA520();
}
