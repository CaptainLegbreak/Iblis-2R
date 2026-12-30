// Finds the entity a key belongs to (searching on from the last hit), gives it a draw component and has that prepared; an entity
// whose draw can't be prepared loses the component again.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <intrin.h>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Registry_14066C7B0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
Registry_14066C7B0* sub_000000014066C7B0();   // 0x000000014066C7B0

// The game's allocator.
struct IMemory_1407BAEE0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IMemory_1407BAEE0* sub_0000000140B3AC60();   // 0x0000000140B3AC60
// iblis: differs the same function, seen through the types this unit names

// A list with room for one entry inside it; the capacity's high bit marks the inline room.
struct Array_1401A97E0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    unsigned long long aInline[1];          // 0x18

    explicit Array_1401A97E0(int) { }
    Array_1401A97E0() : pData(aInline), nSize(0), nCapacity(0x8000000000000001ULL) { }
    ~Array_1401A97E0()
    {
        if (static_cast<long long>(nCapacity) >= 0)
        {
            void* const pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
};
struct Source_1407BAEE0;
struct Ptr_1407C68A0
{
    void* p;
    Ptr_1407C68A0() : p(nullptr) { }
};
struct One_1407C68A0 { void* p; };
struct Two_1407C68A0 { int a, b; };
struct alignas(16) Vec4_1407C68A0 { float x, y, z, w; };
extern const Vec4_1407C68A0 g_0000000141575100;   // 0x0000000141575100
struct Quat_1407C68A0 { __m128 v; Quat_1407C68A0() : v(_mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f)) { } };
struct Ptr2_1407C68A0 { void* p = nullptr; };
// A draw: its state, its parts, and two flags.
struct Draw_1407BAEE0
{
    __m128 v00;          // 0x00
    __m128 v10;   // 0x10
    unsigned char n20;                  // 0x20
    int n24;                            // 0x24
    int n28;                            // 0x28
    float f2C;                       // 0x2C
    float f30;                       // 0x30
    int n34;                           // 0x34
    bool b38;                        // 0x38
    bool b39;                        // 0x39
    bool b3A;                        // 0x3A
    bool b3B;                       // 0x3B
    bool b3C;                       // 0x3C
    bool b3D;                       // 0x3D
    bool b3E;                        // 0x3E
    Two_1407C68A0 t40;              // 0x40
    void* p48;                  // 0x48
    Array_1401A97E0 tParts;                 // 0x50
    One_1407C68A0 p70;
    bool b78;                        // 0x78
    bool b79;                        // 0x79

    Draw_1407BAEE0() : tParts(0) { p48 = nullptr; n20 = 2; tParts.pData = tParts.aInline; v00 = _mm_setzero_ps(); v10 = _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f); n24 = 0; n28 = 0; f2C = 1.0f; f30 = 1.0f; tParts.nCapacity = 0x8000000000000001ULL; n34 = -1; b38 = true; b39 = true; b3A = true; b3B = false; b3C = false; memset(&p70, 0, sizeof(p70)); b3D = false; t40 = Two_1407C68A0(); b3E = true; tParts.nSize = 0; b78 = true; b79 = true; } 
    
    Draw_1407BAEE0(Draw_1407BAEE0&& tOther);   // 0x000000014052FC60
    // iblis: differs its move constructor, under the name another unit gave it
};
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Draw_1407BAEE0>
{
public:
    typedef Draw_1407BAEE0 value_type;
    allocator() {}
    Draw_1407BAEE0* allocate(size_t n) { return static_cast<Draw_1407BAEE0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Draw_1407BAEE0), alignof(Draw_1407BAEE0))); }
    void deallocate(Draw_1407BAEE0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> __declspec(noalias) Draw_1407BAEE0* std::vector<Draw_1407BAEE0>::_Emplace_reallocate<Draw_1407BAEE0>(Draw_1407BAEE0* const pWhere, Draw_1407BAEE0&& tValue);   // 0x00000001407C99E0

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it

// The component's pool, as EnTT lays it out (sigh_storage_mixin over basic_storage): the sparse set, the components, and who is told
// about new ones.
struct Storage_1407C68A0 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Draw_1407BAEE0> tInstances;   // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    Draw_1407BAEE0& Emplace(entt::registry& tRegistry, const entt::entity nEntity)
    {
        tInstances.push_back(Draw_1407BAEE0{});
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
        return tInstances[index(nEntity)];
    }
};
struct Pool_14053EFE0;
struct Registry_14053EFE0
{
    Pool_14053EFE0& Assure();   // 0x000000014053EFE0
};
struct Numbers_1407BAEE0;
bool Prepare(Numbers_1407BAEE0** ppReady, int nNumber, const Source_1407BAEE0* pSource, Draw_1407BAEE0* pDraw);   // 0x00000001407BAEE0
void sub_00000001407C2280(Registry_14053EFE0* pRegistry, unsigned int nEntity);   // 0x00000001407C2280
struct Entry_1407C68A0
{
    unsigned int nKey;                      // 0x00
    unsigned int nEntity;                   // 0x04
};
struct Span_1407C68A0
{
    Entry_1407C68A0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08

    Entry_1407C68A0* begin() const { return pData; }
    Entry_1407C68A0* end() const { return pData + nSize; }
};
// Which entity each key stands for.
struct Table_1407C68A0
{
    void* pUnk00;                           // 0x00
    void* pRegistry;                        // 0x08
    Entry_1407C68A0* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_1407C68A0* End() const { return pEntries + nEntries; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_1407C68A0* Circular(Entry_1407C68A0* pBegin, Entry_1407C68A0* pEnd, Entry_1407C68A0* pHint, unsigned int nKey, const Table_1407C68A0* pTable)
{
    Entry_1407C68A0* p = pHint;
    do
    {
        if (p == pEnd)
        {
            p = pBegin;
            while (p != pHint)
            {
                if (p->nKey == nKey)
                    return p;
                ++p;
            }
            return pTable->End();
        }
        if (p->nKey == nKey)
            break;
        ++p;
    } while (true);
    return p;
}

struct Visitor_1407C68A0
{
    Table_1407C68A0* pTable;                // 0x00
    Entry_1407C68A0** ppHint;               // 0x08
    Numbers_1407BAEE0** ppReady;            // 0x10

    void sub_00000001407C68A0(unsigned int nKey, const Source_1407BAEE0& tFrom) const;   // 0x00000001407C68A0
};

// 0x00000001407C68A0
void Visitor_1407C68A0::sub_00000001407C68A0(unsigned int nKey, const Source_1407BAEE0& tFrom) const
{
    Table_1407C68A0* const p = pTable;
    const Span_1407C68A0& t = reinterpret_cast<const Span_1407C68A0&>(p->pEntries);
    Entry_1407C68A0* const pHint = *ppHint;
    Entry_1407C68A0* pStart = t.begin();
    Entry_1407C68A0*& rStart = pStart;   // non-original: read through a reference, which gives the table and the first entry their registers
    Entry_1407C68A0* const pFirst = rStart;
    Entry_1407C68A0* const pEntry = Circular(pFirst, t.end(), pHint, nKey, p);
    if (pEntry != t.end())
    {
        *ppHint = pEntry;
        const unsigned int nEntity = pEntry->nEntity;
        void* const pRegistry = pTable->pRegistry;
        Storage_1407C68A0* const pPool = (Storage_1407C68A0*)&((Registry_14053EFE0*)pRegistry)->Assure();
        Draw_1407BAEE0* const pTo = &pPool->Emplace(*(entt::registry*)pRegistry, (entt::entity)nEntity);
        if (!Prepare(ppReady, nEntity, &tFrom, pTo))
            sub_00000001407C2280((Registry_14053EFE0*)pTable->pRegistry, nEntity);
    }
}
