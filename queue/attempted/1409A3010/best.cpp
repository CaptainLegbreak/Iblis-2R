typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }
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

// A record created zeroed with a few defaults (0xB0 bytes).
struct Pair_1409A3010
{
    void* pFirst;
    void* pSecond;
    Pair_1409A3010()
    {
        pSecond = nullptr;
        pFirst = nullptr;
    }
};

struct Flags_1409A3010
{
    unsigned short n;
    Flags_1409A3010() : n(0) {}
};

struct Record_1409A3010
{
    void* p00;
    void* p08;
    Pair_1409A3010 t10;                 // 0x10
    void* p20;
    void* p28;
    Pair_1409A3010 t30;                 // 0x30
    Pair_1409A3010 t40;                 // 0x40
    Pair_1409A3010 t50;                 // 0x50
    void* p60;
    int n68;
    Flags_1409A3010 t6C;                // 0x6C
    unsigned short n6E;
    int n70 = -1;                       // 0x70
    int n74 = 1;                        // 0x74
    int n78 = 1;                        // 0x78
    int n7C;
    long long n80 = 1;                  // 0x80
    unsigned char a88[0x20];
    unsigned char nA8 = 0xF;            // 0xA8
    unsigned char aA9[7];
};

struct UniquePtr_1409A3010
{
    Record_1409A3010* p;

    explicit UniquePtr_1409A3010(Record_1409A3010* pValue) : p(pValue) {}
    ~UniquePtr_1409A3010();
};

// Creates a new zeroed record with its defaults and returns it in an owning pointer.
// 0x00000001409A3010
UniquePtr_1409A3010 sub_00000001409A3010()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Record_1409A3010), 0x10);
    Record_1409A3010* pRecord = static_cast<Record_1409A3010*>(pMemory);
    if (pRecord)
        pRecord = new (pRecord) Record_1409A3010();
    return UniquePtr_1409A3010(pRecord);
}
