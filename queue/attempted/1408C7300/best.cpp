#include <iso646.h>
#include <intrin.h>
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedIncrement)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;      // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags); // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct TypeId_1408C7300
{
    int n;
    TypeId_1408C7300() {}
};
__forceinline bool operator==(const TypeId_1408C7300& a, const TypeId_1408C7300& b) { return a.n == b.n; }
extern TypeId_1408C7300 g_0000000141DCC0C4;   // 0x0000000141DCC0C4
// iblis: differs the same record under this unit's own type name

struct Class_1408C7300
{
    virtual void Slot0();
    virtual TypeId_1408C7300 GetType() const;
};
struct Shared_1408C7300
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                        // 0x08
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool IsEqual(const Shared_1408C7300* pOther) const;
};
struct Ref_1408C7300
{
    Shared_1408C7300* pShared;                 // 0x00

    Ref_1408C7300& operator=(const Ref_1408C7300& t) { Set(t.pShared); return *this; }
    void Set(Shared_1408C7300* p)
    {
        Shared_1408C7300* pOld = pShared;
        if (p == pOld)
            return;
        if (p)
        {
            _InterlockedIncrement(&p->nRefs);
            pOld = pShared;
        }
        pShared = p;
        if (pOld  and  _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
        {
            pOld->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pOld, 0);
            else
                sub_0000000140771F10(pOld, 0);
        }
    }
};
struct Source_1408C7300
{
    void* p00;                                  // 0x00
    Class_1408C7300* pClass;                   // 0x08
    char aUnknown10[0x70];
};
Source_1408C7300* sub_00000001408CAEC0(Source_1408C7300* pThis, const Source_1408C7300* pOther);   // 0x00000001408CAEC0
// iblis: differs the same record under this unit's own type name

struct Class0_1408C7300;
inline bool IsType(const TypeId_1408C7300& a, const TypeId_1408C7300& b) { return a.n == b.n; }
inline bool IsSame(const Class_1408C7300* a, const Class_1408C7300* b)
{
    const TypeId_1408C7300 tA = a->GetType();
    const TypeId_1408C7300 tB = b->GetType();
    return tB.n == tA.n;
}
inline bool IsSame2(const Source_1408C7300& a, const Source_1408C7300& b)
{
    const TypeId_1408C7300 tA = a.pClass->GetType();
    const TypeId_1408C7300 tB = b.pClass->GetType();
    return tB.n == tA.n;
}
inline Class_1408C7300* Cast2(const Source_1408C7300& t)
{
    const TypeId_1408C7300 tA = t.pClass->GetType();
    return g_0000000141DCC0C4.n == tA.n ? t.pClass : nullptr;

}
inline Class_1408C7300* Cast(Class_1408C7300* p)
{
    return p->GetType().n == g_0000000141DCC0C4.n ? p : nullptr;
}

struct Owner_1408C7300
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual bool Matches(Class0_1408C7300* pFor, const Source_1408C7300& tMine, const Source_1408C7300& tOther);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual bool Apply(const Source_1408C7300& tFrom, const Ref_1408C7300& tValue);

    bool Check(Class0_1408C7300* pFor, const Source_1408C7300& tMine, const Source_1408C7300& tFrom, const Ref_1408C7300& tNew)
    {
        if (tValue.pShared == tNew.pShared)
            return true;
        return Matches(pFor, tMine, tFrom)  and  tValue.pShared->IsEqual(tNew.pShared);
    }
    void Bind(Source_1408C7300* pMine, const Source_1408C7300& tFrom, const Ref_1408C7300& tNew)
    {
        bBound = true;
        sub_00000001408CAEC0(pMine, &tFrom);
        tValue.Set(tNew.pShared);
        bOther = Cast2(tSource) == nullptr;
    }
    bool BindB(Source_1408C7300* pMine, const Source_1408C7300& tFrom, const Ref_1408C7300& tNew)
    {
        Bind(pMine, tFrom, tNew);
        return true;
    }
    bool Take(Source_1408C7300* pMine, Class0_1408C7300* pFor, const Source_1408C7300& tFrom, const Ref_1408C7300& tNew)
    {
        if (!tValue.pShared)
        {
            Bind(pMine, tFrom, tNew);
            return true;
        }
        return Check(pFor, *pMine, tFrom, tNew);
    }
    __forceinline bool Rest(Source_1408C7300* pMine, Class0_1408C7300* pFor, const Source_1408C7300& tFrom, const Ref_1408C7300& tNew) { const bool b = Take(pMine, pFor, tFrom, tNew); return b ? Apply(tFrom, tNew) : b; }
    __forceinline Source_1408C7300* Pick(const Source_1408C7300& tFrom) { const TypeId_1408C7300 tA = tFrom.pClass->GetType(); const TypeId_1408C7300 tB = tSource.pClass->GetType(); Source_1408C7300* p = &tSource; if (tB.n != tA.n) p = nullptr; return p; }
    __forceinline bool Same3(const Source_1408C7300& tFrom, Source_1408C7300*& pMine) { if (bBound) { const TypeId_1408C7300 tA = tFrom.pClass->GetType(); const TypeId_1408C7300 tB = tSource.pClass->GetType(); pMine = &tSource; return tB.n == tA.n; } pMine = &tSource; return true; }
    bool Fits2(const Source_1408C7300& tFrom) const
    {
        const TypeId_1408C7300 tA = tFrom.pClass->GetType();
        const TypeId_1408C7300 tB = tSource.pClass->GetType();
        return tB.n == tA.n;
    }
    bool Fits(const Source_1408C7300& tFrom) const
    {
        if (bBound)
        {
        const TypeId_1408C7300 tA = tFrom.pClass->GetType();
        const TypeId_1408C7300 tB = tSource.pClass->GetType();
        if (tB.n != tA.n)
            return false;
        }
        return true;
    }
    char aUnknown008[0x1d8];
    bool bBound;                                // 0x1E0
    bool bOther;                                // 0x1E1
    char aUnknown[0xAE];
    Ref_1408C7300 tValue;                      // 0x290
    Source_1408C7300 tSource;                  // 0x298
    int nId;                                    // 0x318

    bool sub_00000001408C7300(Class0_1408C7300* pFor, const Source_1408C7300& tFrom, const Ref_1408C7300& tNew, int nFor);
};

inline Source_1408C7300* Bound(Owner_1408C7300* p, const Source_1408C7300& tFrom)
{
    if (p->bBound)
    {
        const TypeId_1408C7300 tA = tFrom.pClass->GetType();
        const TypeId_1408C7300 tB = p->tSource.pClass->GetType();
        if (tB.n != tA.n)
            return nullptr;
    }
    return &p->tSource;
}
inline Source_1408C7300* BoundB(Owner_1408C7300* p, const Source_1408C7300& tFrom)
{
        const TypeId_1408C7300 tA = tFrom.pClass->GetType();
        const TypeId_1408C7300 tB = p->tSource.pClass->GetType();
        return tB.n != tA.n ? nullptr : &p->tSource;
}
inline Source_1408C7300* BoundB2(Owner_1408C7300* p, const Source_1408C7300& tFrom)
{
    if (!p->bBound) return &p->tSource;
        const TypeId_1408C7300 tA = tFrom.pClass->GetType();
        const TypeId_1408C7300 tB = p->tSource.pClass->GetType();
        if (tB.n == tA.n) return &p->tSource;
        return nullptr;
}
inline bool Same2(Owner_1408C7300* p, const Source_1408C7300& tFrom, Source_1408C7300*& pMine) { if (!p->bBound) { pMine = &p->tSource; return true; } const TypeId_1408C7300 tA = tFrom.pClass->GetType(); const TypeId_1408C7300 tB = p->tSource.pClass->GetType(); pMine = &p->tSource; return tB.n == tA.n; }
inline bool Same(Owner_1408C7300* p, const Source_1408C7300& tFrom, Source_1408C7300*& pMine)
{
    bool b = true;
    if (p->bBound)
    {
        const TypeId_1408C7300 tA = tFrom.pClass->GetType();
        const TypeId_1408C7300 tB = p->tSource.pClass->GetType();
        b = tB.n == tA.n;
    }
    pMine = &p->tSource;
    return b;
}
// Takes a value for this id. The first one binds the source and the value; later ones have to come from the same kind of
// source and be equal to what is bound.
// 0x00000001408C7300
bool Owner_1408C7300::sub_00000001408C7300(Class0_1408C7300* pFor, const Source_1408C7300& tFrom, const Ref_1408C7300& tNew, int nFor)
{
    if (nFor != nId) return false;
    Source_1408C7300* pMine;
    if (bBound) { const TypeId_1408C7300 tA = tFrom.pClass->GetType(); const TypeId_1408C7300 tB = tSource.pClass->GetType(); pMine = &tSource; for (int n = 1; n; --n) {} if (tB.n != tA.n) return false; for (int n = 1; n; --n) {} }
    else { for (int n = 1; n; --n) pMine = &tSource; }
    const bool b = Take(pMine, pFor, tFrom, tNew); for (int n = 1; n; --n) {} return b ? Apply(tFrom, tNew) : b;
}
