// Finds the entity a key belongs to (searching on from the last hit), gives it a component holding the description's
// shared resource, and lists the entity when that resource has loaded; one without a resource loses the component again.
// iblis: std:c++17
#define _HAS_EXCEPTIONS 0
#include <intrin.h>
#include <vector>
#include <atomic>
#include <cstring>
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

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
// The counts of a shared object.
struct RefCount_1407C6AD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C
};
// A shared reference.
struct Handle_140170660
{
    void* pObject;                          // 0x00
    void* pControl;                         // 0x08

    // non-original: cleared and moved as raw numbers, so that the compiler reads the cleared words back as the original does
    Handle_140170660() { _mm_storeu_si128((__m128i*)this, _mm_setzero_si128()); }
    Handle_140170660(Handle_140170660&& t) { ((unsigned long long*)this)[0] = ((unsigned long long*)&t)[0]; ((unsigned long long*)this)[1] = ((unsigned long long*)&t)[1]; t.pObject = nullptr; t.pControl = nullptr; } 
    ~Handle_140170660()
    {
        if (pControl && _InterlockedExchangeAdd(&((RefCount_1407C6AD0*)pControl)->nUses, -1) == 1)
        {
            RefCount_1407C6AD0* const p = (RefCount_1407C6AD0*)pControl;
            p->Destroy();
            const long nOld = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (!(nOld - 1))
                ((RefCount_1407C6AD0*)pControl)->DeleteThis();
        }
    }
    Handle_140170660& operator=(const Handle_140170660& tOther);   // 0x0000000140170660
};
struct Element_1407C97C0
{
    Handle_140170660 tResource;             // 0x00
    int n10 = 0;                            // 0x10
    bool b14 = true;                        // 0x14
    bool b15 = false;                       // 0x15

    Element_1407C97C0() { } 
    Element_1407C97C0(Element_1407C97C0&& t) : tResource(std::move(t.tResource)), n10(t.n10), b14(t.b14), b15(t.b15) { }
};
// The standard allocator with the game's memory behind it.
template <>
class std::allocator<Element_1407C97C0>
{
public:
    typedef Element_1407C97C0 value_type;
    allocator() {}
    Element_1407C97C0* allocate(size_t n) { return static_cast<Element_1407C97C0*>(sub_000000014066C7B0()->Allocate(n * sizeof(Element_1407C97C0), alignof(Element_1407C97C0))); }
    void deallocate(Element_1407C97C0* p, size_t) { if (p) sub_000000014066C7B0()->Free(p); }
    size_t max_size() const { return 0xFFFFFFFF; }
    bool operator==(const allocator&) const { return true; }
    bool operator!=(const allocator&) const { return false; }
};
template<> template<> __declspec(noalias) Element_1407C97C0* std::vector<Element_1407C97C0>::_Emplace_reallocate<Element_1407C97C0>(Element_1407C97C0* const pWhere, Element_1407C97C0&& tValue);   // 0x00000001407C97C0

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it

// The component's pool, as EnTT lays it out (sigh_storage_mixin over basic_storage): the sparse set, the components, and who is told
// about new ones.
struct Storage_1407C6AD0 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Element_1407C97C0> tInstances;   // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    Element_1407C97C0& Emplace(entt::registry& tRegistry, const entt::entity nEntity)
    {
        tInstances.push_back(Element_1407C97C0{});
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
        return tInstances[index(nEntity)];
    }
};
struct Pool_140538AE0;
struct Registry_140538AE0
{
    Pool_140538AE0& Assure();   // 0x0000000140538AE0
};
void sub_00000001407C2340(Registry_140538AE0* pRegistry, unsigned int nEntity);   // 0x00000001407C2340
unsigned long long sub_000000014005F000(const char* pText, unsigned long long nTextSize, const char* pNeedle, unsigned long long nStart, unsigned long long nNeedleSize);   // 0x000000014005F000

// A list of entities; the capacity's high bit marks memory that isn't its own.
struct Array_000000014009C390
{
    unsigned int* pData;                    // 0x00
    unsigned long long nCount;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};
__declspec(noalias) void sub_000000014009C760(Array_000000014009C390* pThis, unsigned long long nRequired);   // 0x000000014009C760
// non-original: the value is passed a second time by value, so that it is stored from its register
inline void PushBack(Array_000000014009C390* pList, const unsigned int& nValue, const unsigned int nCopy)
{
    const unsigned long long nIndex = &nValue - pList->pData;
    if (pList->nCount == pList->nCapacity)
        sub_000000014009C760(pList, pList->nCapacity + 1);
    unsigned int* const pTo = pList->pData + pList->nCount;
    if (nIndex < pList->nCount)
    {
        *pTo = pList->pData[nIndex];
        ++pList->nCount;
    }
    else
    {
        *pTo = nCopy;
        ++pList->nCount;
    }
}

struct Quality_1407C6AD0
{
    char a00[0x48];
    int n48;                                // 0x48
};
struct World_1407C6AD0
{
    char a000[0xA04];
    int nA04;                               // 0xA04
    Quality_1407C6AD0* pA08;                // 0xA08
};
struct Resource_1407C6AD0
{
    char a000[0x128];
    std::atomic<bool> bReady;               // 0x128; an atomic: the loader 0x1407D5A10 tests the same byte the same way and sets it with an exchange (0x1407D5BBF).
                                            // That both hold the same type of object is inferred.
};
struct Source_1407C6AD0
{
    const char* pName;                      // 0x00
    unsigned long long nNameSize;           // 0x08
    char a10[0xA8];                         // 0x10
    Handle_140170660 tResource;             // 0xB8
};
struct Apply_1407C6AD0
{
    World_1407C6AD0** ppWorld;              // 0x00
    Array_000000014009C390* pReady;         // 0x08

    bool operator()(const unsigned int nEntity, const Source_1407C6AD0& tFrom, Element_1407C97C0& tTo) const
    {
        const unsigned int n = nEntity;
        const Handle_140170660& tResource = tFrom.tResource;
        if (tResource.pObject)
        {
        tTo.tResource = tResource;
        tTo.n10 = (*ppWorld)->nA04;
        if (sub_000000014005F000(tFrom.pName, tFrom.nNameSize, "/env/", 0, 5) != (unsigned long long)-1)
        {
            int nQuality = 1;
            const Quality_1407C6AD0* const pQuality = (*ppWorld)->pA08;
            if (pQuality)
                nQuality = pQuality->n48;
            tTo.b14 = nQuality == 1;
            tTo.b15 = false;
        }
        else
            tTo.b15 = true;
        // non-original: the next two lines read the pointer through references, which gives the byte its register
        const Handle_140170660& tIs = tTo.tResource;
        void* pIs = tIs.pObject; void*& rIs = pIs;
        if (((Resource_1407C6AD0*)rIs)->bReady.load())
            PushBack(pReady, n, nEntity);
        return true;
        }
        return false;
    }
};
struct Entry_1407C6AD0
{
    unsigned int nKey;                      // 0x00
    unsigned int nEntity;                   // 0x04
};
struct Span_1407C6AD0
{
    Entry_1407C6AD0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08

    Entry_1407C6AD0* begin() const { return pData; }
    Entry_1407C6AD0* end() const { return pData + nSize; }
};
// Which entity each key stands for.
struct Table_1407C6AD0
{
    void* pUnk00;                           // 0x00
    void* pRegistry;                        // 0x08
    Entry_1407C6AD0* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_1407C6AD0* End() const { return pEntries + nEntries; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_1407C6AD0* Circular(Entry_1407C6AD0* pBegin, Entry_1407C6AD0* pEnd, Entry_1407C6AD0* pHint, unsigned int nKey, const Table_1407C6AD0* pTable)
{
    Entry_1407C6AD0* p = pHint;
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
struct Visitor_1407C6AD0
{
    Table_1407C6AD0* pTable;                // 0x00
    Entry_1407C6AD0** ppHint;               // 0x08
    const Apply_1407C6AD0* pApply;          // 0x10

    void sub_00000001407C6AD0(unsigned int nKey, const Source_1407C6AD0& tFrom) const;   // 0x00000001407C6AD0
};

// 0x00000001407C6AD0
void Visitor_1407C6AD0::sub_00000001407C6AD0(unsigned int nKey, const Source_1407C6AD0& tFrom) const
{
    Table_1407C6AD0* const p = pTable;
    const Span_1407C6AD0& t = reinterpret_cast<const Span_1407C6AD0&>(p->pEntries);
    Entry_1407C6AD0* const pHint = *ppHint;
    Entry_1407C6AD0* pStart = t.begin();
    Entry_1407C6AD0*& rStart = pStart;   // non-original: read through a reference, which gives the table and the first entry their registers
    Entry_1407C6AD0* const pFirst = rStart;
    Entry_1407C6AD0* pFound = Circular(pFirst, t.end(), pHint, nKey, p); Entry_1407C6AD0*& pEntry = pFound;   // non-original: as above
    if (pEntry != t.end())
    {
        *ppHint = pEntry;
        unsigned int nFound = pEntry->nEntity; const unsigned int& nEntity = nFound;
        void* const pRegistry = pTable->pRegistry;
        Storage_1407C6AD0* const pPool = (Storage_1407C6AD0*)&((Registry_140538AE0*)pRegistry)->Assure();
        Element_1407C97C0* const pTo = &pPool->Emplace(*(entt::registry*)pRegistry, (entt::entity)nEntity);
        if (!(*pApply)(nEntity, tFrom, *pTo))
            sub_00000001407C2340((Registry_140538AE0*)pTable->pRegistry, nEntity);
    }
}
