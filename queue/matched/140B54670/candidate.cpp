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

struct Hooks_140B40DC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Hooks_140B40DC0* sub_0000000140B2F0D0();   // 0x0000000140B2F0D0
// iblis: differs callers use the adapter through its allocator interface (Free at slot 4)

struct Pool_140B54670
{
    sub_0000000140BC7BB0_Object tObject;

    ~Pool_140B54670()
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


// Memory with the allocator it came from.
struct Block_140B54670
{
    sub_0000000140BC7BB0_Allocator* pAllocator;     // 0x00
    void* pMemory;                                  // 0x08

    ~Block_140B54670() { pAllocator->Free(pMemory); }
};
// The same with the allocator's low bit set when the memory is not ours.
struct Name_140B54670
{
    unsigned long long nAllocatorTagged;            // 0x00
    void* pMemory;                                  // 0x08

    ~Name_140B54670()
    {
        if (!(*reinterpret_cast<unsigned char*>(&nAllocatorTagged) & 1))
            reinterpret_cast<sub_0000000140BC7BB0_Allocator*>(nAllocatorTagged & ~1ull)->Free(pMemory);
    }
};
// An array whose memory starts eight bytes before its first element.
struct Extra_140B54670
{
    char aUnknown00[0x10];
    char* pItems;                                   // 0x10

    ~Extra_140B54670()
    {
        char* pFirst = pItems;
        if (pFirst)
            sub_0000000140B2F0D0()->Free(pFirst - 8);
    }
};
struct Stream_140B54670
{
    Block_140B54670 tFirst;                         // 0x000
    char aUnknown010[0x08];
    Block_140B54670 tSecond;                        // 0x018
    char aUnknown028[0x08];
    Pool_140B54670 tPool;                           // 0x030
    CRITICAL_SECTION tLock;                         // 0x0C8
    char aUnknown0F0[0x120 - 0x0F0];
    Name_140B54670 tName;                           // 0x120
    char aUnknown130[0x17C - 0x130];
    bool bOwnsExtra;                                // 0x17C
    Extra_140B54670* pExtra;                        // 0x180

    ~Stream_140B54670()
    {
        Extra_140B54670* pOwned = pExtra;
        if (pOwned && bOwnsExtra)
        {
            pOwned->~Extra_140B54670();
            sub_0000000140B2F0D0()->Free(pOwned);
        }
        DeleteCriticalSection(&tLock);
    }
};

// Destroys the stream: its extra data when it owns it, then its lock, name, pool and two blocks of memory.
// 0x0000000140B54670
void sub_0000000140B54670(Stream_140B54670* pStream)
{
    pStream->~Stream_140B54670();
}
