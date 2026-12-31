// iblis: std:c++17
// Finds the entity a key belongs to (searching on from the last hit) and gives it a terrain decal made from the description; the
// component is taken off again when that names no terrain layer.
#include <intrin.h>
#include <cstdint>
#include <cstring>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880

struct Vec3_1408973F0
{
    float x, y, z;
};
// Where a decal's pictures lie in the shared texture; 0xFFFF: it has none.
struct Places_1408973F0
{
    unsigned int n00 = 0xFFFF;                       // 0x00
    unsigned int n04 = 0xFFFF;                       // 0x04
    unsigned int n08 = 0xFFFF;                       // 0x08
    unsigned int n0C = 0xFFFF;                       // 0x0C
    unsigned int n10 = 0xFFFF;                       // 0x10
    unsigned int n14 = 0xFFFF;                       // 0x14
    unsigned int n18 = 0xFFFF;                       // 0x18
    unsigned int n1C = 0xFFFF;                       // 0x1C
};
// What a decal is made of: which of its pictures it has, and the files they are in.
struct Description_1408973F0
{
    unsigned int nFlags = 0;                         // 0x00
    const char* p08 = nullptr;                       // 0x08
    const char* p10 = nullptr;                       // 0x10
    const char* p18 = nullptr;                       // 0x18
    const char* p20 = nullptr;                       // 0x20
};
struct Decal_1408973F0
{
    unsigned long long nHandle;                      // 0x00
    Places_1408973F0 tPlaces;                        // 0x08
};
struct Decals_1408973F0
{
    Decal_1408973F0 Alloc(const Description_1408973F0& t);   // 0x0000000140864540
};
// A string with room for characters of its own.
struct String_1408973F0
{
    char* pData;                                     // 0x00
    unsigned long long nSize;                        // 0x08
    unsigned long long nCapacity;                    // 0x10
    char aBuffer[0xA0];                              // 0x18

    const char* c_str() const { return pData; }
};
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
// A string with room for 0x7F characters of its own; the capacity's top bit is set while the text is there.
struct Layer_1408973F0
{
    char* pData;                                     // 0x00
    unsigned long long nSize;                        // 0x08
    unsigned long long nCapacity;                    // 0x10
    char aBuffer[0x80];                              // 0x18

    __forceinline Layer_1408973F0()
    {
        pData = aBuffer;
        nSize = 0;
        aBuffer[0] = 0;
        nCapacity = 0x800000000000007Full;
    }
    __forceinline ~Layer_1408973F0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
    __forceinline Layer_1408973F0& operator=(const Layer_1408973F0& t)
    {
        if (this != &t)
            ((String_1400357E0*)this)->assign(t.pData, t.nSize);
        return *this;
    }
    __forceinline bool empty() const { return nSize == 0; }
};
// The part of a component pool that takes an entity out of it.
struct Listener_1408973F0
{
    void (*pfnCall)(void* pContext, void* pRegistry, unsigned int nEntity);
    void* pContext;
};

struct PackedVector_1408973F0
{
    unsigned int* pBegin;
    unsigned int* pEnd;

    unsigned int& back() { return pEnd[-1]; }
    unsigned int& operator[](unsigned long long n) { return pBegin[n]; }
    void pop_back() { --pEnd; }
};

struct RemovePool_1408973F0
{
    virtual void Slot0();
    virtual void SwapAndPop(unsigned int nPosition);
    unsigned int** ppSparse;                    // 0x08
    char aUnk10[0x10];
    PackedVector_1408973F0 tPacked;             // 0x20
    char aUnk30[0x38];
    Listener_1408973F0* pListenersBegin;        // 0x68
    Listener_1408973F0* pListenersEnd;          // 0x70

    __forceinline void Remove(void* pRegistry, unsigned int nEntity)
    {
        Listener_1408973F0* pEnd = pListenersEnd;
        for (Listener_1408973F0* p = pListenersBegin; p != pEnd; ++p)
            p->pfnCall(p->pContext, pRegistry, nEntity);
        unsigned int* pSlot = &ppSparse[(nEntity >> 8) & 0xFFF][nEntity & 0xFF];
        unsigned int nPosition = *pSlot;
        unsigned int nLast = tPacked.back();
        ppSparse[(nLast >> 8) & 0xFFF][nLast & 0xFF] = nPosition;
        tPacked[nPosition] = nLast;
        *pSlot = 0xFFFFF;
        tPacked.pop_back();
        SwapAndPop(nPosition);
    }
};
struct Look_1408973F0
{
    int nC0;                                         // 0xC0
    float fC4;                                       // 0xC4
    int nC8;                                         // 0xC8
    float fCC;                                       // 0xCC
};
struct Object_1408973F0
{
    Places_1408973F0 tPlaces;                        // 0x00
    long long nHandle = -1;                          // 0x20
    Layer_1408973F0 tLayer;                          // 0x28
    Look_1408973F0 tC0{};                            // 0xC0
    bool bD0 = false;                                // 0xD0

    __forceinline Object_1408973F0() {}
    Object_1408973F0(Object_1408973F0&& tOther);           // 0x0000000140533B80
};
struct Source_1408973F0
{
    String_1408973F0 t00;                            // 0x00
    String_1408973F0 tB8;                            // 0xB8
    String_1408973F0 t170;                           // 0x170
    Layer_1408973F0 tLayer;                          // 0x228
    int n2C0;                                        // 0x2C0
    float f2C4;                                      // 0x2C4
    int n2C8;                                        // 0x2C8
    float f2CC;                                      // 0x2CC
};
// Makes the entity's decal from the description; false when that names no terrain layer.
struct Apply_1408973F0
{
    __forceinline bool operator()(unsigned int nEntity, const Source_1408973F0& tFrom, Object_1408973F0& tTo) const
    {
        tTo.tLayer = tFrom.tLayer;
        if (tTo.tLayer.empty())
        {
            sub_0000000140B57020("TerrainDecalComponent", 4, "<>", 0, "Decal with no terrain layer");
            return false;
        }
        Description_1408973F0 t;
        t.nFlags |= 1;
        t.nFlags |= 2;
        t.nFlags |= 4;
        t.nFlags |= 8;
        t.nFlags |= 16;
        t.nFlags |= 64;
        t.p08 = tFrom.t00.c_str();
        t.p10 = tFrom.tB8.c_str();
        t.p18 = tFrom.t170.c_str();
        const Decal_1408973F0 tDecal = reinterpret_cast<Decals_1408973F0*>((char*)sub_00000001407EA880() + 0x25F68)->Alloc(t);
        tTo.nHandle = tDecal.nHandle;
        tTo.tPlaces = tDecal.tPlaces;
        tTo.tC0.nC0 = tFrom.n2C0;
        tTo.tC0.fC4 = tFrom.f2C4;
        tTo.tC0.nC8 = tFrom.n2C8;
        tTo.tC0.fCC = tFrom.f2CC;
        return true;
    }
};
typedef Object_1408973F0 Element_1408973F0;
template<> template<> Element_1408973F0* std::vector<Element_1408973F0>::_Emplace_reallocate<Element_1408973F0>(Element_1408973F0* const pWhere, Element_1408973F0&& tValue);   // 0x0000000140899E60
// iblis: differs the standard library's own name for it

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Pool_140539740 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Element_1408973F0> tInstances;   // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    __forceinline Element_1408973F0& Emplace(entt::registry& tRegistry, const entt::entity nEntity)
    {
        tInstances.push_back(Element_1408973F0{});
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
        return tInstances[index(nEntity)];
    }
};
struct Registry_140539740
{
    Pool_140539740& Assure();   // 0x0000000140539740
};
struct Entry_1408973F0
{
    unsigned int nKey;                      // 0x00
    unsigned int nEntity;                   // 0x04
};
struct Span_1408973F0
{
    Entry_1408973F0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08

    Entry_1408973F0* begin() const { return pData; }
    Entry_1408973F0* end() const { return pData + nSize; }
};
// Which entity each key stands for.
struct Table_1408973F0
{
    void* pUnk00;                           // 0x00
    void* pRegistry;                        // 0x08
    Entry_1408973F0* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_1408973F0* End() const { return pEntries + nEntries; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_1408973F0* Circular(Entry_1408973F0* pBegin, Entry_1408973F0* pEnd, Entry_1408973F0* pHint, unsigned int nKey, const Table_1408973F0* pTable)
{
    Entry_1408973F0* p = pHint;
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

struct Visitor_1408973F0
{
    Table_1408973F0* pTable;                // 0x00
    Entry_1408973F0** ppHint;               // 0x08

    void sub_00000001408973F0(unsigned int nKey, const Source_1408973F0& tFrom) const;   // 0x00000001408973F0
};

// 0x00000001408973F0
void Visitor_1408973F0::sub_00000001408973F0(unsigned int nKey, const Source_1408973F0& tFrom) const
{
    Table_1408973F0* const p = pTable;
    const Span_1408973F0& t = reinterpret_cast<const Span_1408973F0&>(p->pEntries);
    Entry_1408973F0* const pHint = *ppHint;
    Entry_1408973F0* pStart = t.begin();
    Entry_1408973F0*& rStart = pStart;   // non-original: read through a reference, which gives the table and the first entry their registers
    Entry_1408973F0* const pFirst = rStart;
    Entry_1408973F0* const pEntry = Circular(pFirst, t.end(), pHint, nKey, p);
    if (pEntry != t.end())
    {
        *ppHint = pEntry;
        const unsigned int nEntity = pEntry->nEntity;
        void* const pRegistry = pTable->pRegistry;
        Pool_140539740& tPool = ((Registry_140539740*)pRegistry)->Assure();
        Element_1408973F0& tTo = tPool.Emplace(*(entt::registry*)pRegistry, (entt::entity)nEntity);
        if (!Apply_1408973F0()(nEntity, tFrom, tTo))
        {
            void* const pOwner = pTable->pRegistry;
            reinterpret_cast<RemovePool_1408973F0&>(((Registry_140539740*)pOwner)->Assure()).Remove(pOwner, nEntity);
        }
    }
}
