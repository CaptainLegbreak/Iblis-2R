typedef unsigned long long size_t;
[[nodiscard]] inline void* __cdecl operator new(size_t _Size, void* _Where) noexcept { (void)_Size; return _Where; }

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

// A 32-byte slot; its constructor and destructor are out of line.
struct Slot_140AAB070
{
    int n0;                             // 0x00
    void* p8;                           // 0x08
    int n10;                            // 0x10
    int n14;                            // 0x14
    int n18;                            // 0x18

    Slot_140AAB070();   // 0x0000000140AAFF10
    // iblis: differs the vector constructor iterator takes the constructor's address, so it is this slot's constructor here
    ~Slot_140AAB070();   // 0x0000000140AAFF50
    // iblis: differs the vector constructor iterator takes the destructor's address, so it is this slot's destructor here
};

// A header, sixteen slots and four counters (0x240 bytes).
struct Table_140AAB070
{
    int n0;                             // 0x000
    void* p8;                           // 0x008
    int n10;                            // 0x010
    int n14;                            // 0x014
    int n18;                            // 0x018
    Slot_140AAB070 aSlots[16];          // 0x020
    int n220;                           // 0x220
    int n224;                           // 0x224
    int n228;                           // 0x228
    int n22C;                           // 0x22C
    void* p230;                         // 0x230
    int n238;                           // 0x238

    Table_140AAB070() : n0(0), p8(nullptr), n10(0), n18(0), n220(0), n228(0), p230(nullptr), n238(0) {}
};

struct TablePtr_140AAB070
{
    Table_140AAB070* p;
    ~TablePtr_140AAB070();
};

// Makes a new table from the default allocator.
// 0x0000000140AAB070
TablePtr_140AAB070 sub_0000000140AAB070()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Table_140AAB070), 0x10);
    TablePtr_140AAB070 tResult;
    tResult.p = pMemory ? new (pMemory) Table_140AAB070() : nullptr;
    return tResult;
}
