// iblis: std:c++17
// Finds the entity a light belongs to (searching on from the last hit), gives it a light component and fills that in from the
// description.
#include <intrin.h>
#include <algorithm>
#include <cstdint>
#include <initializer_list>
#include <limits>
#include <vector>
#define ENTT_PAGE_SIZE 1024
#include "entt/entt.hpp"

struct Vec3_140897EF0
{
    float x, y, z;

    __forceinline void Fill(float f)
    {
        for (int i = 0; i < 3; ++i)
            (&x)[i] = f;
    }
};
static __forceinline Vec3_140897EF0 operator*(const Vec3_140897EF0& v, float f)
{
    return { v.x * f, v.y * f, v.z * f };
}
template <class T> static __forceinline const T& Clamp(const T& t, const T& tLow, const T& tHigh)
{
    return t < tLow ? tLow : tHigh < t ? tHigh : t;
}
// Two numbers from 0 to 1, each packed into 16 bits.
struct Packed_140897EF0
{
    unsigned short a[2];

    __forceinline Packed_140897EF0(std::initializer_list<float> t)
    {
        const unsigned short nMax = (std::numeric_limits<unsigned short>::max)();
        const float fLow = 0.0f;
        for (int i = 0; i < 2; ++i)
            a[i] = (unsigned short)(int)(Clamp(t.begin()[i], fLow, 1.0f) * nMax);
    }
};

// A light: where it is, how strong and which colour.
struct Light_140897EF0
{
    Vec3_140897EF0 vPosition;                               // 0x00
    float fIntensity;                                       // 0x0C
    Vec3_140897EF0 vColor;                                  // 0x10
    float f1C;                                              // 0x1C

    __forceinline Light_140897EF0()
    {
        fIntensity = 191.0f; 
        vPosition.Fill(0.0f);
        vColor.Fill(191.0f);
        f1C = 1.0f;
    }
};
// The component: a light and how it reaches its surroundings.
struct Component_1405383E0 : Light_140897EF0
{
    float f20 = 4.0f;                                       // 0x20
    Packed_140897EF0 t24{ 1.0f, 1.0f };                     // 0x24
    int n28 = -1;                                           // 0x28
    int n2C = 0;                                            // 0x2C
    unsigned int nTarget = 0xFFFFF;                         // 0x30, no entity
    int n34 = 1;                                            // 0x34

    __forceinline Component_1405383E0() {}
};
struct Vector_1405383E0;
Component_1405383E0* sub_00000001408993D0(Vector_1405383E0* pVector, Component_1405383E0* pWhere);   // 0x00000001408993D0
struct Vector_1405383E0
{
    Component_1405383E0* pFirst;            // 0x00
    Component_1405383E0* pLast;             // 0x08
    Component_1405383E0* pEnd;              // 0x10

    __forceinline Component_1405383E0& EmplaceBack()
    {
        Component_1405383E0* const pWhere = pLast;
        if (pWhere != pEnd)
        {
            new (pWhere) Component_1405383E0;
            ++pLast;
            return *pWhere;
        }
        return *sub_00000001408993D0(this, pWhere);
    }
};

template<> void entt::basic_sparse_set<entt::entity>::emplace(const entt::entity nEntity);   // 0x00000001404CAC50
// iblis: differs EnTT's own name for it

// The component's pool, as EnTT lays it out: the sparse set, the components, and who is told about new ones.
struct Pool_140538270 : entt::basic_sparse_set<entt::entity>
{
    Vector_1405383E0 tInstances;   // 0x38
    entt::sigh<void(entt::registry&, const entt::entity)> tConstruction;   // 0x50

    __forceinline Component_1405383E0& Emplace(entt::registry& tRegistry, const entt::entity nEntity)
    {
        tInstances.EmplaceBack();
        entt::basic_sparse_set<entt::entity>::emplace(nEntity);
        tConstruction.publish(tRegistry, nEntity);
        return tInstances.pFirst[index(nEntity)];
    }
};
struct Registry_140538270
{
    Pool_140538270& Assure();   // 0x0000000140538270
};
struct Registry_1405351B0;
unsigned long long sub_00000001405353A0(Registry_1405351B0* pRegistry, unsigned int nEntity);   // 0x00000001405353A0

struct Source_140897EF0
{
    Vec3_140897EF0 vColor;                  // 0x00
    float fIntensity;                       // 0x0C
    float f10;                              // 0x10
    float f14;                              // 0x14
    int n18;                                // 0x18
    float f1C;                              // 0x1C
    float f20;                              // 0x20
};

struct Entry_140897EF0
{
    unsigned int nKey;                      // 0x00
    unsigned int nEntity;                   // 0x04
};
struct Span_140897EF0
{
    Entry_140897EF0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08

    Entry_140897EF0* begin() const { return pData; }
    Entry_140897EF0* end() const { return pData + nSize; }
};
// Which entity each key stands for.
struct Table_140897EF0
{
    void* pUnk00;                           // 0x00
    void* pRegistry;                        // 0x08
    Entry_140897EF0* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_140897EF0* End() const { return pEntries + nEntries; }
};

// Looks for the key from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_140897EF0* Circular(Entry_140897EF0* pBegin, Entry_140897EF0* pEnd, Entry_140897EF0* pHint, unsigned int nKey, const Table_140897EF0* pTable)
{
    Entry_140897EF0* p = pHint;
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

// Fills in the entity's light from the description.
struct Apply_140897EF0
{
    Table_140897EF0* pTable;                // 0x00

    void operator()(unsigned int nEntity, const Source_140897EF0& tFrom, Component_1405383E0& tTo) const
    {
        tTo.nTarget = nEntity;
        const float fScale = tFrom.fIntensity * 0.0795774683f;
        tTo.fIntensity = fScale;
        tTo.vColor = tFrom.vColor * fScale;
        tTo.f1C = tFrom.f10;
        tTo.f20 = tFrom.f14;
        tTo.n34 = tFrom.n18;
        tTo.t24 = Packed_140897EF0{ tFrom.f1C, tFrom.f20 };
        Registry_1405351B0* const pRegistry = (Registry_1405351B0*)pTable->pRegistry;
        tTo.n28 = -1;
        sub_00000001405353A0(pRegistry, nEntity);
    }
};
struct Visitor_140897EF0
{
    Table_140897EF0* pTable;                // 0x00
    Entry_140897EF0** ppHint;               // 0x08
    const Apply_140897EF0* pApply;          // 0x10

    void sub_0000000140897EF0(unsigned int nKey, const Source_140897EF0& tFrom) const;   // 0x0000000140897EF0
};

// 0x0000000140897EF0
void Visitor_140897EF0::sub_0000000140897EF0(unsigned int nKey, const Source_140897EF0& tFrom) const
{
    Table_140897EF0* const p = pTable;
    const Span_140897EF0& t = reinterpret_cast<const Span_140897EF0&>(p->pEntries);
    Entry_140897EF0* const pHint = *ppHint;
    Entry_140897EF0* const pFirst = t.begin();
    Entry_140897EF0* const pEntry = Circular(pFirst, t.end(), pHint, nKey, p);
    if (pEntry != t.end())
    {
        *ppHint = pEntry;
        const unsigned int nEntity = pEntry->nEntity;
        void* const pRegistry = pTable->pRegistry;
        Pool_140538270& tPool = ((Registry_140538270*)pRegistry)->Assure();
        Component_1405383E0& tTo = tPool.Emplace(*(entt::registry*)pRegistry, (entt::entity)nEntity);
        (*pApply)(nEntity, tFrom, tTo);
    }
}
