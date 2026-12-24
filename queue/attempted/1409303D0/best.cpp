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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_0000000141E3F448;   // 0x0000000141E3F448
extern IAllocator* g_0000000141E3F510;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141E3F510)
    {
        g_0000000141E3F448.pVtbl = g_000000014169B820;
        g_0000000141E3F510 = reinterpret_cast<IAllocator*>(&g_0000000141E3F448);
    }
    return g_0000000141E3F510;
}

// A record created zeroed with a few defaults (0xB0 bytes).
struct Pair_1409303D0
{
    void* pFirst;
    void* pSecond;
    Pair_1409303D0()
    {
        pSecond = nullptr;
        pFirst = nullptr;
    }
};

struct Flags_1409303D0
{
    unsigned short n;
    Flags_1409303D0() : n(0) {}
};

struct Record_1409303D0
{
    void* p00;
    void* p08;
    Pair_1409303D0 t10;                 // 0x10
    void* p20;
    void* p28;
    Pair_1409303D0 t30;                 // 0x30
    Pair_1409303D0 t40;                 // 0x40
    Pair_1409303D0 t50;                 // 0x50
    void* p60;
    int n68;
    Flags_1409303D0 t6C;                // 0x6C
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

struct UniquePtr_1409303D0
{
    Record_1409303D0* p;

    explicit UniquePtr_1409303D0(Record_1409303D0* pValue) : p(pValue) {}
    ~UniquePtr_1409303D0();
};

// Creates a new zeroed record with its defaults and returns it in an owning pointer.
// 0x00000001409303D0
UniquePtr_1409303D0 sub_00000001409303D0()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Record_1409303D0), 0x10);
    Record_1409303D0* pRecord = static_cast<Record_1409303D0*>(pMemory);
    if (pRecord)
        pRecord = new (pRecord) Record_1409303D0();
    return UniquePtr_1409303D0(pRecord);
}
