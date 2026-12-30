// Finds the entity a description belongs to (searching on from the last hit), copies the description into the entity's
// component and announces the change; unless the description's last flag is set, the entity gets a tag as well.
#include <intrin.h>
struct Pool_140525150;
struct Registry_140525150
{
    Pool_140525150& Assure();   // 0x0000000140525150
};
struct Listener_1404E61C0
{
    void (*pfnNotify)(void* pContext, void* pSource, int nValue);
    void* pContext;
};
struct Notifier_1404E61C0
{
    char aUnk00[0x38];
    Listener_1404E61C0* pListenersBegin;   // 0x38
    Listener_1404E61C0* pListenersEnd;     // 0x40
};
void sub_00000001404CAC50(Notifier_1404E61C0* pNotifier, int nValue);   // 0x00000001404CAC50
struct Pool_14053CC70;
struct Registry_14053CC70
{
    Pool_14053CC70& Assure();   // 0x000000014053CC70
};
void sub_00000001405B1390(void* pSource, int nValue);   // 0x00000001405B1390

struct Vector3 { float fX, fY, fZ; };

// The component, as far as it is written here.
struct Component_1405B1060
{
    bool b00;                               // 0x00
    __m128 v10;                             // 0x10
    __m128 v20;                             // 0x20
    char pad30[0x18];
    float f48, f4C, f50, f54, f58, f5C, f60, f64, f68, f6C, f70, f74, f78, f7C, f80, f84, f88, f8C, f90, f94;
    char pad98[0xA5 - 0x98];
    bool bA5;                               // 0xA5
};
struct Registry_1405B1060;
Component_1405B1060* sub_00000001405B11F0(Pool_140525150* pPool, Registry_1405B1060* pRegistry, unsigned int nEntity);   // 0x00000001405B11F0

struct Source_1405CBED0
{
    bool b00;                               // 0x00
    Vector3 v04;                            // 0x04
    Vector3 v10;                            // 0x10
    float f1C, f20, f24, f28, f2C, f30, f34, f38, f3C, f40, f44, f48, f4C, f50, f54, f58;
    bool b5C;                               // 0x5C
};

struct Entry_1405CBED0 { unsigned int nId; unsigned int nEntity; };
struct Entries_1405CBED0
{
    Entry_1405CBED0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08

    Entry_1405CBED0* begin() const { return pData; }
    Entry_1405CBED0* end() const { return pData + nSize; }
};
struct Context_1405CBED0
{
    void* p00;
    Registry_1405B1060* pRegistry;          // 0x08
    Entry_1405CBED0* pEntries;              // 0x10
    unsigned long long nEntries;            // 0x18

    Entry_1405CBED0* End() const { return pEntries + nEntries; }
};

inline __m128 Load3(const Vector3& v)
{
    return _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd(reinterpret_cast<const double*>(&v.fX))), _mm_load_ss(&v.fZ));
}

// Looks for the id from the place of the last hit to the end, then from the start up to that place.
static __forceinline Entry_1405CBED0* Find(Entry_1405CBED0* pBegin, Entry_1405CBED0* pEnd, Entry_1405CBED0* pHint, unsigned int nId, const Context_1405CBED0* pTable)
{
    Entry_1405CBED0* p = pHint;
    do
    {
        if (p == pEnd)
        {
            p = pBegin;
            while (p != pHint)
            {
                if (p->nId == nId)
                    return p;
                ++p;
            }
            return pTable->End();
        }
        if (p->nId == nId)
            break;
        ++p;
    } while (true);
    return p;
}

// Copies a description into the entity's component.
struct Apply_1405CBED0
{
    Context_1405CBED0* pContext;            // 0x00

    void operator()(unsigned int nEntity, Component_1405B1060* pTo, const Source_1405CBED0& tSource) const
    {
        pTo->b00 = tSource.b00;
        pTo->v10 = Load3(tSource.v04);
        pTo->v20 = Load3(tSource.v10);
        pTo->f6C = tSource.f1C;
        pTo->f70 = tSource.f20;
        pTo->f74 = tSource.f24;
        pTo->f4C = tSource.f28;
        pTo->f48 = tSource.f2C;
        pTo->f50 = tSource.f30;
        pTo->f54 = tSource.f34;
        pTo->f58 = tSource.f38;
        pTo->f60 = tSource.f3C;
        pTo->f64 = tSource.f40;
        pTo->f68 = tSource.f44;
        pTo->f78 = tSource.f48;
        pTo->f84 = tSource.f4C;
        pTo->f90 = tSource.f50;
        pTo->f8C = tSource.f54;
        pTo->f94 = tSource.f58;
        const bool bOff = tSource.b5C;
        pTo->bA5 = bOff;
        if (!bOff)
        {
            Registry_1405B1060* pThat = pContext->pRegistry;
            Notifier_1404E61C0* pTags = (Notifier_1404E61C0*)&((Registry_14053CC70*)pThat)->Assure();
            sub_00000001404CAC50(pTags, nEntity);
            Listener_1404E61C0* pEnd = pTags->pListenersEnd;
            for (Listener_1404E61C0* p = pTags->pListenersBegin; p != pEnd; ++p)
                p->pfnNotify(p->pContext, pThat, nEntity);
        }
        sub_00000001405B1390(pContext->pRegistry, nEntity);
    }
};

struct Visitor_1405CBED0
{
    Context_1405CBED0* pContext;            // 0x00
    Entry_1405CBED0** ppLast;               // 0x08
    const Apply_1405CBED0* pApply;           // 0x10

    void sub_00000001405CBED0(unsigned int nId, const Source_1405CBED0& tSource) const;   // 0x00000001405CBED0
};

// 0x00000001405CBED0
void Visitor_1405CBED0::sub_00000001405CBED0(unsigned int nId, const Source_1405CBED0& tSource) const
{
    Context_1405CBED0* const pHere = pContext;
    const Entries_1405CBED0& tEntries = reinterpret_cast<const Entries_1405CBED0&>(pHere->pEntries);
    Entry_1405CBED0* const pHint = *ppLast;
    Entry_1405CBED0* const pFirst = tEntries.begin();
    Entry_1405CBED0* const pFound = Find(pFirst, tEntries.end(), pHint, nId, pHere);
    if (pFound != tEntries.end())
    {
        *ppLast = pFound;
        const unsigned int nEntity = pFound->nEntity;
        Registry_1405B1060* pRegistry = pContext->pRegistry;
        Pool_140525150& tPool = ((Registry_140525150*)pRegistry)->Assure();
        Component_1405B1060* pTo = sub_00000001405B11F0(&tPool, pRegistry, nEntity);
        (*pApply)(nEntity, pTo, tSource);
    }
}
