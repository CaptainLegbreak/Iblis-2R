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

// A 32-byte slot; its constructor and destructor are out of line.
struct Slot_140B25070
{
    int n0;                             // 0x00
    void* p8;                           // 0x08
    int n10;                            // 0x10
    int n14;                            // 0x14
    int n18;                            // 0x18

    Slot_140B25070();   // 0x0000000140B29FB0
    // iblis: differs the vector constructor iterator takes the constructor's address, so it is this slot's constructor here
    ~Slot_140B25070();   // 0x0000000140B29FF0
    // iblis: differs the vector constructor iterator takes the destructor's address, so it is this slot's destructor here
};

// A header, sixteen slots and four counters (0x240 bytes).
struct Table_140B25070
{
    int n0;                             // 0x000
    void* p8;                           // 0x008
    int n10;                            // 0x010
    int n14;                            // 0x014
    int n18;                            // 0x018
    Slot_140B25070 aSlots[16];          // 0x020
    int n220;                           // 0x220
    int n224;                           // 0x224
    int n228;                           // 0x228
    int n22C;                           // 0x22C
    void* p230;                         // 0x230
    int n238;                           // 0x238

    Table_140B25070() : n0(0), p8(nullptr), n10(0), n18(0), n220(0), n228(0), p230(nullptr), n238(0) {}
};

struct TablePtr_140B25070
{
    Table_140B25070* p;
    ~TablePtr_140B25070();
};

// Makes a new table from the default allocator.
// 0x0000000140B25070
TablePtr_140B25070 sub_0000000140B25070()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(Table_140B25070), 0x10);
    TablePtr_140B25070 tResult;
    tResult.p = pMemory ? new (pMemory) Table_140B25070() : nullptr;
    return tResult;
}
