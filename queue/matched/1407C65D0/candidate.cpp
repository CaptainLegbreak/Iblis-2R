// iblis: std:c++17
// Finds the entity a key belongs to (searching on from the last hit) and gives it a component with the textures that a list of files names.
#include <intrin.h>
#include <atomic>
#include <cstdint>
#include <cstring>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880

struct Resource_14051CD50
{
    char pad00[0xC4];
    std::atomic<int> nRefs;                 // 0xC4
    unsigned char nState;                   // 0xC8
    // An atomic load between the compiler barriers of its header, copied from 0x14051CD50, whose body is inlined here: the read is at
    // 0x1407C678D in this function, and the locked write of the same byte is at 0x1407CE7A7 (+0xC8).
    bool IsReady() const { _ReadWriteBarrier(); const unsigned char n = nState; _ReadWriteBarrier(); return n == 4; }
};
void Release(Resource_14051CD50* pShared);   // 0x00000001408AAD30
// iblis: differs it takes the object to release (rcx is set for the call here)

struct RefPtr
{
    Resource_14051CD50* pShared;            // 0x00

    __forceinline RefPtr() : pShared(nullptr) {}
    __forceinline RefPtr(const RefPtr& t) : pShared(t.pShared)
    {
        if (pShared)
            pShared->nRefs.fetch_add(1);
    }
    __forceinline RefPtr(RefPtr&& t) : pShared(t.pShared) { t.pShared = nullptr; }
    __forceinline ~RefPtr()
    {
        if (pShared)
            Release(pShared);
    }
};
struct Lookup_14051CD50
{
    RefPtr tShared;                         // 0x00
    bool bFlag;                             // 0x08
};
// The argument copy of a reference; the callee releases it.
struct Texture_1408E14C0
{
    Resource_14051CD50* p;                  // 0x00

    __forceinline Texture_1408E14C0(const RefPtr& t) : p(t.pShared)
    {
        if (p)
            p->nRefs.fetch_add(1);
    }
};
struct Owner_1408E14C0
{
    void* p;                                // 0x00
};
void sub_00000001408E14C0(Texture_1408E14C0* pTexture, Owner_1408E14C0* pOwner);   // 0x00000001408E14C0
// iblis: differs both classes go by address, as the original passes them

struct Textures_1407C65D0
{
    // noalias is non-original: the link saw that the lookup keeps no pointer to its result.
    __declspec(noalias) Lookup_14051CD50 sub_000000014053E790(const char* szPath);   // 0x000000014053E790

    // The texture of a file, with its loading started if need be.
    __forceinline RefPtr Get(const char* szPath)
    {
        const Lookup_14051CD50 tFound = sub_000000014053E790(szPath);
        if (!tFound.tShared.pShared)
            return RefPtr();
        if (!tFound.tShared.pShared->IsReady() && !tFound.bFlag)
        {
            Owner_1408E14C0 tNone = { nullptr };   // the empty owner is a local here, not a parameter as in 0x14051CD50
            Texture_1408E14C0 tTexture(tFound.tShared);
            sub_00000001408E14C0(&tTexture, &tNone);
        }
        return tFound.tShared;
    }
};
// A string with room for characters of its own.
struct String_1407C65D0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0xA0];                     // 0x18
};
struct OwnerArray_14050F9D0;
void sub_000000014050F9D0(OwnerArray_14050F9D0* pArray, unsigned long long nCount);   // 0x000000014050F9D0
struct Array_140510050;
void sub_0000000140510050(Array_140510050* pThis, Array_140510050* pOther);   // 0x0000000140510050
struct PointerArray_14050F960;
void sub_000000014050F960(PointerArray_14050F960* pArray);   // 0x000000014050F960

// A list of textures with room for 16 inside it; the capacity's top bit is set while they are there.
struct Textures16_1407C65D0
{
    RefPtr* pData;                          // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aStorage[16 * sizeof(void*)];      // 0x18

    __forceinline Textures16_1407C65D0() { nSize = 0; pData = (RefPtr*)aStorage; nCapacity = 0x8000000000000010ull; }
    __forceinline Textures16_1407C65D0(Textures16_1407C65D0&& tOther)
    {
        nSize = 0; pData = (RefPtr*)aStorage; nCapacity = 0x8000000000000010ull;
        sub_0000000140510050((Array_140510050*)this, (Array_140510050*)&tOther);
    }
    __forceinline ~Textures16_1407C65D0() { sub_000000014050F960((PointerArray_14050F960*)this); }
    __forceinline void PushBack(RefPtr&& t)
    {
        const unsigned long long nIndex = &t - pData;
        const unsigned long long nRoom = nCapacity & 0x7FFFFFFFFFFFFFFFull;
        if (nSize == nRoom)
            sub_000000014050F9D0((OwnerArray_14050F9D0*)this, nRoom + 1);
        RefPtr* const pTo = &pData[nSize];
        if (nIndex < nSize)
            new (pTo) RefPtr(static_cast<RefPtr&&>(pData[nIndex]));
        else
            new (pTo) RefPtr(static_cast<RefPtr&&>(t));
        ++nSize;
    }
};
struct Object_1407C65D0
{
    Textures16_1407C65D0 tTextures;                  // 0x00
};
struct Source_1407C65D0
{
    const String_1407C65D0* pData;                   // 0x00
    unsigned long long nSize;                        // 0x08
};
typedef Object_1407C65D0 Element_1407C65D0;
template<> template<> Element_1407C65D0* std::vector<Element_1407C65D0>::_Emplace_reallocate<Element_1407C65D0>(Element_1407C65D0* const pWhere, Element_1407C65D0&& tValue);   // 0x00000001407C9500
// iblis: differs the standard library's own name for it

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Pool_14051DBB0 : entt::basic_sparse_set<entt::entity>
{
    std::vector<Element_1407C65D0> tInstances;   // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    __forceinline Element_1407C65D0& Emplace(entt::registry& tRegistry, const entt::entity nEntity)
    {
        tInstances.push_back(Element_1407C65D0{});
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
        return tInstances[index(nEntity)];
    }
};
struct Registry_14051DBB0
{
    Pool_14051DBB0& Assure();   // 0x000000014051DBB0
};
struct Entry_1407C65D0
{
    unsigned int nKey;                      // 0x00
    unsigned int nEntity;                   // 0x04
};
struct Span_1407C65D0
{
    Entry_1407C65D0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08

    Entry_1407C65D0* begin() const { return pData; }
    Entry_1407C65D0* end() const { return pData + nSize; }
};
// Which entity each key stands for.
struct Table_1407C65D0
{
    void* pUnk00;                           // 0x00
    void* pRegistry;                        // 0x08
    Entry_1407C65D0* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_1407C65D0* End() const { return pEntries + nEntries; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_1407C65D0* Circular(Entry_1407C65D0* pBegin, Entry_1407C65D0* pEnd, Entry_1407C65D0* pHint, unsigned int nKey, const Table_1407C65D0* pTable)
{
    Entry_1407C65D0* p = pHint;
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

struct Visitor_1407C65D0
{
    Table_1407C65D0* pTable;                // 0x00
    Entry_1407C65D0** ppHint;               // 0x08

    void sub_00000001407C65D0(unsigned int nKey, const Source_1407C65D0& tFrom) const;   // 0x00000001407C65D0
};

// 0x00000001407C65D0
void Visitor_1407C65D0::sub_00000001407C65D0(unsigned int nKey, const Source_1407C65D0& tFrom) const
{
    Table_1407C65D0* const p = pTable;
    const Span_1407C65D0& t = reinterpret_cast<const Span_1407C65D0&>(p->pEntries);
    Entry_1407C65D0* const pHint = *ppHint;
    Entry_1407C65D0* pStart = t.begin();
    Entry_1407C65D0*& rStart = pStart;   // non-original: read through a reference, which gives the table and the first entry their registers
    Entry_1407C65D0* const pFirst = rStart;
    Entry_1407C65D0* const pEntry = Circular(pFirst, t.end(), pHint, nKey, p);
    if (pEntry != t.end())
    {
        *ppHint = pEntry;
        const unsigned int nEntity = pEntry->nEntity;
        void* const pRegistry = pTable->pRegistry;
        Pool_14051DBB0& tPool = ((Registry_14051DBB0*)pRegistry)->Assure();
        Element_1407C65D0& tTo = tPool.Emplace(*(entt::registry*)pRegistry, (entt::entity)nEntity);
        for (const String_1407C65D0* it = tFrom.pData, *const itEnd = tFrom.pData + tFrom.nSize; it != itEnd; ++it)
            tTo.tTextures.PushBack(reinterpret_cast<Textures_1407C65D0*>((char*)sub_00000001407EA880() + 0x164B8)->Get(it->pData));
    }
}
