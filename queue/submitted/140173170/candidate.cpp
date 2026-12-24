// iblis: std:c++17
#include <algorithm>
#include <cstdint>
#include <iterator>
#include <tuple>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Components of an entity: where it stands, and which unit it shows (two kinds).
struct Transform_140173170 { int aData[52]; };
struct Entity_140174FA0 { int aData[32]; };
struct Entity_1401751D0 { int aData[68]; };

template<class Component> using Pool = typename entt::storage_traits<entt::entity, Component>::storage_type;

struct Array_000000014009C390;
void sub_000000014009C390(Array_000000014009C390* pArray, const int& nValue);   // 0x000000014009C390
struct Array_000000014009C390
{
    typedef int value_type;
    void push_back(const int& nValue) { sub_000000014009C390(this, nValue); }

    int* pData;                                 // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// An array whose first 64 values live in the object itself.
struct InlineArray_140173170 : Array_000000014009C390
{
    int aInline[64];                            // 0x18

    InlineArray_140173170()
    {
        pData = aInline;
        nCount = 0;
        nCapacity = 64;
        bNotOwned = 1;
    }
    ~InlineArray_140173170()
    {
        int* pMemory = pData;
        if (!bNotOwned)
            sub_0000000140B3AC60()->Free(pMemory);
    }
};

typedef int Element_140177960;
struct Less
{
    bool operator()(const Element_140177960& tLeft, const Element_140177960& tRight) const { return tLeft < tRight; }
};
void sub_0000000140177240(Element_140177960* pFirst, Element_140177960* pLast, long long nDepth, Less tLess);   // 0x0000000140177240

// Copies a sorted range, leaving out what equals its predecessor.
template<class In, class Out> inline Out UniqueCopy(In pFirst, In pLast, const Out& tOut_)
{
    Out tOut = tOut_;
    if (pFirst != pLast)
    {
        *tOut++ = *pFirst;
        for (In p = pFirst + 1; p != pLast; ++p)
        {
            if (!(*pFirst == *p))
            {
                pFirst = p;
                *tOut++ = *p;
            }
        }
    }
    return tOut;
}

inline void Sort(Element_140177960* pFirst, Element_140177960* pLast, Less tLess)
{
    sub_0000000140177240(pFirst, pLast, pLast - pFirst, tLess);
}

// Collects the ids of the units of one kind within a radius, and keeps the farthest one (0x140176CC0).
struct Closure_140176CC0
{
    Transform_140173170* pOrigin;
    float* pRadiusSquared;
    int* pType;
    Array_000000014009C390* pFound;
    float* pBestDistance;
    int* pBestId;

    void operator()(entt::entity entity, Transform_140173170& tTransform, Entity_140174FA0& tEntity) const;
    void operator()(entt::entity entity, Transform_140173170& tTransform, Entity_1401751D0& tEntity) const;
};

typedef entt::basic_view<entt::entity, entt::exclude_t<>, Transform_140173170, Entity_140174FA0> ViewFirst_140173170;
typedef entt::basic_view<entt::entity, entt::exclude_t<>, Transform_140173170, Entity_1401751D0> ViewSecond_140173170;
// basic_view::each for this search, one instance for each view (the views are final, so the instances are declared beside them).
struct EachFirst_140173170
{
    void each(Closure_140176CC0 tVisit) const;   // 0x0000000140174FA0
};
struct EachSecond_140173170
{
    void each(Closure_140176CC0 tVisit) const;   // 0x00000001401751D0
};

// basic_registry::assure for each component: its pool, made on first use.
struct Registry_140175400
{
    Pool<Transform_140173170>& Assure();   // 0x0000000140175400
};
struct Registry_1401739D0
{
    Pool<Entity_140174FA0>& Assure();   // 0x00000001401739D0
};
struct Registry_140173C70
{
    Pool<Entity_1401751D0>& Assure();   // 0x0000000140173C70
};
struct Registry_140173170
{
    ViewFirst_140173170 ViewFirst() { return { ((Registry_140175400*)this)->Assure(), ((Registry_1401739D0*)this)->Assure() }; }
    ViewSecond_140173170 ViewSecond() { return { ((Registry_140175400*)this)->Assure(), ((Registry_140173C70*)this)->Assure() }; }
};
void* sub_000000014066B4D0();   // 0x000000014066B4D0

#pragma pack(push, 1)
struct Record_14009AA00
{
    char unk0x00[0x9E];
    int nCategory;                          // 0x9E
    char unk0xA2[0xBB - 0xA2];
    int nLinked;                            // 0xBB
    char unk0xBF[0x138 - 0xBF];
};
#pragma pack(pop)

struct DataTables_14009AA00
{
    char unk0x00[0x4E0];
    Record_14009AA00* pRecords;             // 0x4E0
    int nRecords;                           // 0x4E8
};

struct Scale_14009B960
{
    float fValue;                           // 0x00
    int nPad;                               // 0x04
};

extern DataTables_14009AA00* g_0000000141D259F0;   // 0x0000000141D259F0
extern bool g_0000000141C79046;   // 0x0000000141C79046
extern void* g_0000000141D39CE0;   // 0x0000000141D39CE0
extern unsigned long long g_0000000141D39CE8;   // 0x0000000141D39CE8

inline Record_14009AA00* GetRecord_14009B960(int nIndex)
{
    DataTables_14009AA00* pTables = g_0000000141D259F0;
    int nRecords = pTables->nRecords;
    if (!nRecords)
        return nullptr;
    if (nIndex < 0 || nIndex >= nRecords)
        return nullptr;
    Record_14009AA00* pRecord = &pTables->pRecords[nIndex];
    if ((*(char*)&g_0000000141C79046))
    {
        int nLinked = pRecord->nLinked;
        if (nLinked > 0 && nLinked < nRecords)
            pRecord = &pTables->pRecords[nLinked];
    }
    return pRecord;
}

namespace
{
// Its body is here because the link knew which registers it leaves alone (r10 and r11).
// Returns the scale of the record's category (taken from the linked record when linking is on), or of category 1 when it has none.
// 0x000000014009B960
__declspec(noinline) float sub_000000014009B960(int nIndex)
{
    int nCategory = 1;
    Record_14009AA00* pRecord = GetRecord_14009B960(nIndex);
    if (pRecord)
    {
        int nValue = pRecord->nCategory;
        if (nValue >= 0 && (unsigned long long)nValue < g_0000000141D39CE8)
            nCategory = nValue;
    }
    return ((Scale_14009B960*)g_0000000141D39CE0)[nCategory].fValue;
}
}

// A pointer in a class of its own with a constructor, passed by value: with plain pointers the compiler (which protects this
// function's buffer) keeps the parameters' home slots free and pushes rbx and rsi.
template<class T> struct Pointer_140173170
{
    T* p;
    Pointer_140173170(T* pObject) : p(pObject) {}
};

// Collects the ids of all units of a type near a place, each once, and gives the farthest one.
// 0x0000000140173170
void sub_0000000140173170(const Pointer_140173170<Transform_140173170> tOrigin, int nType, const Pointer_140173170<Array_000000014009C390> tOut, int* pBestId)
{
    float fRadius = sub_000000014009B960(nType) * 2.5f;
    float fRadiusSquared = fRadius * fRadius;
    InlineArray_140173170 tFound;
    float fBestDistance;
    Closure_140176CC0 tVisit = { tOrigin.p, &fRadiusSquared, &nType, &tFound, &fBestDistance, pBestId };
    Registry_140173170* pRegistry = (Registry_140173170*)sub_000000014066B4D0();
    reinterpret_cast<const EachFirst_140173170&>(static_cast<const ViewFirst_140173170&>(pRegistry->ViewFirst())).each(tVisit);
    reinterpret_cast<const EachSecond_140173170&>(static_cast<const ViewSecond_140173170&>(pRegistry->ViewSecond())).each(tVisit);
    Sort(tFound.pData, tFound.pData + tFound.nCount, Less());
    UniqueCopy(tFound.pData, tFound.pData + tFound.nCount, std::back_inserter(*tOut.p));
}
