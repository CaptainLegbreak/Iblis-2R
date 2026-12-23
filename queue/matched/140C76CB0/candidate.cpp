// Replaces the owned record at +0x40 with a new empty one (made with the default allocator, installed on first use)
// and deletes the old one.
#include <new>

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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

inline IAllocator* GetAllocator_140C76CB0()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct RecordVtbl_1404DF480;
extern const RecordVtbl_1404DF480 g_00000001417364A8;   // 0x00000001417364A8

template <unsigned long long N>
struct FixedString_140C76CB0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: pData is the local buffer
    char aBuffer[N + 4];                    // 0x18

    FixedString_140C76CB0()
    {
        nSize = 0;
        pData = aBuffer;
        *pData = 0;
        nCapacity = (long long)(0x8000000000000000ull | N);
    }
};

struct Entry_140C76CB0
{
    char a[0x78];
};

template <unsigned long long N>
struct FixedVector_140C76CB0
{
    Entry_140C76CB0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    Entry_140C76CB0 aBuffer[N];             // 0x18

    FixedVector_140C76CB0()
    {
        pData = aBuffer;
        nCapacity = (long long)(0x8000000000000000ull | N);
        nSize = 0;
    }
};

struct RecordBase_140C76CB0
{
    const void* pVtbl;                      // 0x00
    int n08 = 0xC;                          // 0x08
    void* p10 = nullptr;                    // 0x10
    void* p18 = nullptr;                    // 0x18
    void* p20 = nullptr;                    // 0x20
    int n28 = 0;                            // 0x28

    explicit RecordBase_140C76CB0(const void* pVtblIn) { pVtbl = pVtblIn; }
};

struct Record_140C76CB0 : RecordBase_140C76CB0
{
    FixedString_140C76CB0<0x3C> tFirst;     // 0x30
    FixedString_140C76CB0<0x7C> tSecond;    // 0x88
    char pad0x120[0x20];                    // 0x120
    FixedVector_140C76CB0<8> tEntries;      // 0x140

    Record_140C76CB0() : RecordBase_140C76CB0(&g_00000001417364A8) {}
};

struct Deletable_140C76CB0
{
    virtual void Destroy(int nFlags);
};

struct Owner_140C76CB0
{
    char pad0x00[0x40];
    Deletable_140C76CB0* pRecord;           // 0x40

    void Reset();
};

// 0x0000000140C76CB0
void Owner_140C76CB0::Reset()
{
    void* pMemory = GetAllocator_140C76CB0()->Allocate(sizeof(Record_140C76CB0), 0x10);
    Deletable_140C76CB0* pNew = pMemory ? reinterpret_cast<Deletable_140C76CB0*>(new (pMemory) Record_140C76CB0()) : nullptr;
    Deletable_140C76CB0* pOld = pRecord;
    pRecord = pNew;
    if (pOld)
        pOld->Destroy(1);
}
