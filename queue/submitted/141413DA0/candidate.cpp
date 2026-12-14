typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }
extern "C" void* memset(void*, int, unsigned long long);
#pragma intrinsic(memset)

struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}


extern const char g_000000014180C688[];   // 0x000000014180C688

// A string with a 16-byte inline buffer; the capacity's top bit marks the buffer as not owned.
struct String_141413DA0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10
    char aInline[0x10];             // 0x18

    String_141413DA0()
    {
        nSize = 0;
        unsigned long long nInline = 0x800000000000000FULL;
        pData = aInline;
        nCapacity = nInline;
        *pData = 0;
    }
};

struct Object_141413DA0
{
    const void* pVtbl;              // 0x00
    String_141413DA0 tName;         // 0x08
    unsigned char aValue30[4];      // 0x30
    int nValue34;                   // 0x34
    int nValue38;                   // 0x38
    int nValue3C;                   // 0x3C
    int nValue40;                   // 0x40
    int nValue44;                   // 0x44
    bool bFlag48;                   // 0x48
    int nValue4C;                   // 0x4C
    int nValue50;                   // 0x50

    Object_141413DA0()
        : pVtbl(g_000000014180C688), nValue34(0), nValue38(0), nValue3C(0), nValue40(0),
          nValue44(0), bFlag48(false), nValue4C(0), nValue50(0)
    {
        memset(aValue30, 0, sizeof(aValue30));
    }
};

// Allocates and constructs an empty object.
// 0x0000000141413DA0
Object_141413DA0* sub_0000000141413DA0()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Object_141413DA0), 0x10);
    return pMemory ? new (pMemory) Object_141413DA0 : 0;
}
