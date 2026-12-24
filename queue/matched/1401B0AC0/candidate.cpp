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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// Components of an entity: where it stands, and which unit it shows (two kinds).
struct Transform_1401B0AC0 { int aData[52]; };
struct Entity_1401B28F0 { int aData[32]; };
struct Entity_1401B2B20 { int aData[68]; };

template<class Component> using Pool = typename entt::storage_traits<entt::entity, Component>::storage_type;

struct Array_00000001400AD110;
void sub_00000001400AD110(Array_00000001400AD110* pArray, const int& nValue);   // 0x00000001400AD110
struct Array_00000001400AD110
{
    typedef int value_type;
    void push_back(const int& nValue) { sub_00000001400AD110(this, nValue); }

    int* pData;                                 // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
};

// An array whose first 64 values live in the object itself.
struct InlineArray_1401B0AC0 : Array_00000001400AD110
{
    int aInline[64];                            // 0x18

    InlineArray_1401B0AC0()
    {
        pData = aInline;
        nCount = 0;
        nCapacity = 64;
        bNotOwned = 1;
    }
    ~InlineArray_1401B0AC0()
    {
        int* pMemory = pData;
        if (!bNotOwned)
            sub_0000000140BB4BD0()->Free(pMemory);
    }
};

typedef int Element_1401B52B0;
struct Less
{
    bool operator()(const Element_1401B52B0& tLeft, const Element_1401B52B0& tRight) const { return tLeft < tRight; }
};
void sub_00000001401B4B90(Element_1401B52B0* pFirst, Element_1401B52B0* pLast, long long nDepth, Less tLess);   // 0x00000001401B4B90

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

inline void Sort(Element_1401B52B0* pFirst, Element_1401B52B0* pLast, Less tLess)
{
    sub_00000001401B4B90(pFirst, pLast, pLast - pFirst, tLess);
}

// Collects the ids of the units of one kind within a radius, and keeps the farthest one (0x1401B4610).
struct Closure_1401B4610
{
    Transform_1401B0AC0* pOrigin;
    float* pRadiusSquared;
    int* pType;
    Array_00000001400AD110* pFound;
    float* pBestDistance;
    int* pBestId;

    void operator()(entt::entity entity, Transform_1401B0AC0& tTransform, Entity_1401B28F0& tEntity) const;
    void operator()(entt::entity entity, Transform_1401B0AC0& tTransform, Entity_1401B2B20& tEntity) const;
};

typedef entt::basic_view<entt::entity, entt::exclude_t<>, Transform_1401B0AC0, Entity_1401B28F0> ViewFirst_1401B0AC0;
typedef entt::basic_view<entt::entity, entt::exclude_t<>, Transform_1401B0AC0, Entity_1401B2B20> ViewSecond_1401B0AC0;
// basic_view::each for this search, one instance for each view (the views are final, so the instances are declared beside them).
struct EachFirst_1401B0AC0
{
    void each(Closure_1401B4610 tVisit) const;   // 0x00000001401B28F0
};
struct EachSecond_1401B0AC0
{
    void each(Closure_1401B4610 tVisit) const;   // 0x00000001401B2B20
};

// basic_registry::assure for each component: its pool, made on first use.
struct Registry_1401B2D50
{
    Pool<Transform_1401B0AC0>& Assure();   // 0x00000001401B2D50
};
struct Registry_1401B1320
{
    Pool<Entity_1401B28F0>& Assure();   // 0x00000001401B1320
};
struct Registry_1401B15C0
{
    Pool<Entity_1401B2B20>& Assure();   // 0x00000001401B15C0
};
struct Registry_1401B0AC0
{
    ViewFirst_1401B0AC0 ViewFirst() { return { ((Registry_1401B2D50*)this)->Assure(), ((Registry_1401B1320*)this)->Assure() }; }
    ViewSecond_1401B0AC0 ViewSecond() { return { ((Registry_1401B2D50*)this)->Assure(), ((Registry_1401B15C0*)this)->Assure() }; }
};
void* sub_00000001406DB100();   // 0x00000001406DB100

#pragma pack(push, 1)
struct Record_1400AB780
{
    char unk0x00[0x9E];
    int nCategory;                          // 0x9E
    char unk0xA2[0xBB - 0xA2];
    int nLinked;                            // 0xBB
    char unk0xBF[0x138 - 0xBF];
};
#pragma pack(pop)

struct DataTables_1400AB780
{
    char unk0x00[0x518];
    Record_1400AB780* pRecords;             // 0x518
    int nRecords;                           // 0x520
};

struct Scale_1400AC6E0
{
    float fValue;                           // 0x00
    int nPad;                               // 0x04
};

extern DataTables_1400AB780* g_0000000141E14C70;   // 0x0000000141E14C70
extern bool g_0000000141D6826A;   // 0x0000000141D6826A
extern void* g_0000000141E28F60;   // 0x0000000141E28F60
extern unsigned long long g_0000000141E28F68;   // 0x0000000141E28F68

inline Record_1400AB780* GetRecord_1400AC6E0(int nIndex)
{
    DataTables_1400AB780* pTables = g_0000000141E14C70;
    int nRecords = pTables->nRecords;
    if (!nRecords)
        return nullptr;
    if (nIndex < 0 || nIndex >= nRecords)
        return nullptr;
    Record_1400AB780* pRecord = &pTables->pRecords[nIndex];
    if ((*(char*)&g_0000000141D6826A))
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
// 0x00000001400AC6E0
__declspec(noinline) float sub_00000001400AC6E0(int nIndex)
{
    int nCategory = 1;
    Record_1400AB780* pRecord = GetRecord_1400AC6E0(nIndex);
    if (pRecord)
    {
        int nValue = pRecord->nCategory;
        if (nValue >= 0 && (unsigned long long)nValue < g_0000000141E28F68)
            nCategory = nValue;
    }
    return ((Scale_1400AC6E0*)g_0000000141E28F60)[nCategory].fValue;
}
}

// A pointer in a class of its own with a constructor, passed by value: with plain pointers the compiler (which protects this
// function's buffer) keeps the parameters' home slots free and pushes rbx and rsi.
template<class T> struct Pointer_1401B0AC0
{
    T* p;
    Pointer_1401B0AC0(T* pObject) : p(pObject) {}
};

// Collects the ids of all units of a type near a place, each once, and gives the farthest one.
// 0x00000001401B0AC0
void sub_00000001401B0AC0(const Pointer_1401B0AC0<Transform_1401B0AC0> tOrigin, int nType, const Pointer_1401B0AC0<Array_00000001400AD110> tOut, int* pBestId)
{
    float fRadius = sub_00000001400AC6E0(nType) * 2.5f;
    float fRadiusSquared = fRadius * fRadius;
    InlineArray_1401B0AC0 tFound;
    float fBestDistance;
    Closure_1401B4610 tVisit = { tOrigin.p, &fRadiusSquared, &nType, &tFound, &fBestDistance, pBestId };
    Registry_1401B0AC0* pRegistry = (Registry_1401B0AC0*)sub_00000001406DB100();
    reinterpret_cast<const EachFirst_1401B0AC0&>(static_cast<const ViewFirst_1401B0AC0&>(pRegistry->ViewFirst())).each(tVisit);
    reinterpret_cast<const EachSecond_1401B0AC0&>(static_cast<const ViewSecond_1401B0AC0&>(pRegistry->ViewSecond())).each(tVisit);
    Sort(tFound.pData, tFound.pData + tFound.nCount, Less());
    UniqueCopy(tFound.pData, tFound.pData + tFound.nCount, std::back_inserter(*tOut.p));
}
