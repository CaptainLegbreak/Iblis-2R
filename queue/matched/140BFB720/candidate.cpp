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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

inline IAllocator* GetAllocator_140BFB720()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct RecordVtbl_140492CA0;
extern const RecordVtbl_140492CA0 g_00000001416499E8;   // 0x00000001416499E8

template <unsigned long long N>
struct FixedString_140BFB720
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, negative: pData is the local buffer
    char aBuffer[N + 4];                    // 0x18

    FixedString_140BFB720()
    {
        nSize = 0;
        pData = aBuffer;
        *pData = 0;
        nCapacity = (long long)(0x8000000000000000ull | N);
    }
};

struct Entry_140BFB720
{
    char a[0x78];
};

template <unsigned long long N>
struct FixedVector_140BFB720
{
    Entry_140BFB720* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    Entry_140BFB720 aBuffer[N];             // 0x18

    FixedVector_140BFB720()
    {
        pData = aBuffer;
        nCapacity = (long long)(0x8000000000000000ull | N);
        nSize = 0;
    }
};

struct RecordBase_140BFB720
{
    const void* pVtbl;                      // 0x00
    int n08 = 0xC;                          // 0x08
    void* p10 = nullptr;                    // 0x10
    void* p18 = nullptr;                    // 0x18
    void* p20 = nullptr;                    // 0x20
    int n28 = 0;                            // 0x28

    explicit RecordBase_140BFB720(const void* pVtblIn) { pVtbl = pVtblIn; }
};

struct Record_140BFB720 : RecordBase_140BFB720
{
    FixedString_140BFB720<0x3C> tFirst;     // 0x30
    FixedString_140BFB720<0x7C> tSecond;    // 0x88
    char pad0x120[0x20];                    // 0x120
    FixedVector_140BFB720<8> tEntries;      // 0x140

    Record_140BFB720() : RecordBase_140BFB720(&g_00000001416499E8) {}
};

struct Deletable_140BFB720
{
    virtual void Destroy(int nFlags);
};

struct Owner_140BFB720
{
    char pad0x00[0x40];
    Deletable_140BFB720* pRecord;           // 0x40

    void Reset();
};

// 0x0000000140BFB720
void Owner_140BFB720::Reset()
{
    void* pMemory = GetAllocator_140BFB720()->Allocate(sizeof(Record_140BFB720), 0x10);
    Deletable_140BFB720* pNew = pMemory ? reinterpret_cast<Deletable_140BFB720*>(new (pMemory) Record_140BFB720()) : nullptr;
    Deletable_140BFB720* pOld = pRecord;
    pRecord = pNew;
    if (pOld)
        pOld->Destroy(1);
}
