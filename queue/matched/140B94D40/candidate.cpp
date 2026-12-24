typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept
{
    (void)_Size;
    return _Where;
}

struct IAllocator_415AEB00;
typedef void* (*AllocFn_140B94D40)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_140B94D40 { void* pSlot0; AllocFn_140B94D40 pfnAlloc; };
struct IAllocator_415AEB00 { AllocatorVtbl_140B94D40* pVtbl; };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern void* g_00000001416DF278[];   // 0x00000001416DF278

// A generated message with its members cleared.
struct Message_140B94D40
{
    const void* pVtbl;                      // 0x00
    unsigned long long n08;                 // 0x08
    int n10;                                // 0x10
    int n14;                                // 0x14
    unsigned long long n18;                 // 0x18
    unsigned long long n20;                 // 0x20

    __forceinline Message_140B94D40()
    {
        pVtbl = g_00000001416DF278;
        n08 = 0;
        n14 = 0;
        n10 = 0;
        n18 = 0;
        n20 = 0;
    }
};

struct Messages_140B94D40
{
    Message_140B94D40* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    Messages_140B94D40(unsigned long long nCount);
};

// Constructs an array of nCount default messages on the global allocator.
// 0x0000000140B94D40
Messages_140B94D40::Messages_140B94D40(unsigned long long nCount)
{
    IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
    AllocFn_140B94D40 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
    Message_140B94D40* pNew = (Message_140B94D40*)pfnAlloc(pAllocator, nCount * sizeof(Message_140B94D40), 0x10);
    for (Message_140B94D40* p = pNew; p != pNew + nCount; ++p)
        new (p) Message_140B94D40;
    nSize = nCount;
    nCapacity = nCount & 0x7FFFFFFFFFFFFFFF;
    pData = pNew;
}
