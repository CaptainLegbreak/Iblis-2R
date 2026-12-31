#include <intrin.h>
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedIncrement)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;      // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags); // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct TypeId_1408C8A60
{
    int n;
    TypeId_1408C8A60() {}
};
extern TypeId_1408C8A60 g_0000000141DCC0C4;   // 0x0000000141DCC0C4
// iblis: differs the same record under this unit's own type name

struct Class_1408C8A60
{
    virtual void Slot0();
    virtual TypeId_1408C8A60 GetType() const;
};
struct Shared_1408C8A60
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                        // 0x08
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual bool IsEqual(const Shared_1408C8A60* pOther) const;
};
struct Ref_1408C8A60
{
    Shared_1408C8A60* pShared;                 // 0x00

    Ref_1408C8A60& operator=(const Ref_1408C8A60& t) { Set(t.pShared); return *this; }
    void Set(Shared_1408C8A60* p)
    {
        Shared_1408C8A60* pOld = pShared;
        if (p == pOld)
            return;
        if (p)
        {
            _InterlockedIncrement(&p->nRefs);
            pOld = pShared;
        }
        pShared = p;
        if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
        {
            pOld->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pOld, 0);
            else
                sub_0000000140771F10(pOld, 0);
        }
    }
};
struct Source_1408C8A60
{
    void* p00;                                  // 0x00
    Class_1408C8A60* pClass;                   // 0x08
    char aUnknown10[0x60];
};
Source_1408C8A60* sub_00000001408CB060(Source_1408C8A60* pThis, const Source_1408C8A60* pOther);   // 0x00000001408CB060
// iblis: differs the same record under this unit's own type name

struct Class0_1408C8A60;
inline bool IsType(const TypeId_1408C8A60& a, const TypeId_1408C8A60& b) { return a.n == b.n; }
inline bool IsSame(const Class_1408C8A60* a, const Class_1408C8A60* b)
{
    const TypeId_1408C8A60 tA = a->GetType();
    const TypeId_1408C8A60 tB = b->GetType();
    return tB.n == tA.n;
}
inline bool IsSame2(const Source_1408C8A60& a, const Source_1408C8A60& b)
{
    const TypeId_1408C8A60 tA = a.pClass->GetType();
    const TypeId_1408C8A60 tB = b.pClass->GetType();
    return tB.n == tA.n;
}
inline Class_1408C8A60* Cast2(const Source_1408C8A60& t)
{
    const TypeId_1408C8A60 tA = t.pClass->GetType();
    return g_0000000141DCC0C4.n == tA.n ? t.pClass : nullptr;

}
inline Class_1408C8A60* Cast(Class_1408C8A60* p)
{
    return p->GetType().n == g_0000000141DCC0C4.n ? p : nullptr;
}

struct Owner_1408C8A60
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual bool Matches(Class0_1408C8A60* pFor, const Source_1408C8A60& tMine, const Source_1408C8A60& tOther);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual bool Apply(const Source_1408C8A60& tFrom, const Ref_1408C8A60& tValue);

    bool Check(Class0_1408C8A60* pFor, const Source_1408C8A60& tMine, const Source_1408C8A60& tFrom, const Ref_1408C8A60& tNew)
    {
        if (tValue.pShared == tNew.pShared)
            return true;
        return Matches(pFor, tMine, tFrom) && tValue.pShared->IsEqual(tNew.pShared);
    }
    void Bind(Source_1408C8A60* pMine, const Source_1408C8A60& tFrom, const Ref_1408C8A60& tNew)
    {
        bBound = true;
        sub_00000001408CB060(pMine, &tFrom);
        tValue.Set(tNew.pShared);
        bOther = Cast2(tSource) == nullptr;
    }
    bool BindB(Source_1408C8A60* pMine, const Source_1408C8A60& tFrom, const Ref_1408C8A60& tNew)
    {
        Bind(pMine, tFrom, tNew);
        return true;
    }
    bool Take(Source_1408C8A60* pMine, Class0_1408C8A60* pFor, const Source_1408C8A60& tFrom, const Ref_1408C8A60& tNew)
    {
        if (!tValue.pShared)
        {
            Bind(pMine, tFrom, tNew);
            return true;
        }
        return Check(pFor, *pMine, tFrom, tNew);
    }
    bool Fits2(const Source_1408C8A60& tFrom) const
    {
        const TypeId_1408C8A60 tA = tFrom.pClass->GetType();
        const TypeId_1408C8A60 tB = tSource.pClass->GetType();
        return tB.n == tA.n;
    }
    bool Fits(const Source_1408C8A60& tFrom) const
    {
        if (bBound)
        {
        const TypeId_1408C8A60 tA = tFrom.pClass->GetType();
        const TypeId_1408C8A60 tB = tSource.pClass->GetType();
        if (tB.n != tA.n)
            return false;
        }
        return true;
    }
    char aUnknown008[0x498];
    bool bBound;                                // 0x4A0
    bool bOther;                                // 0x4A1
    char aUnknown[0xAE];
    Ref_1408C8A60 tValue;                      // 0x550
    Source_1408C8A60 tSource;                  // 0x558
    int nId;                                    // 0x5C8

    bool sub_00000001408C8A60(Class0_1408C8A60* pFor, const Source_1408C8A60& tFrom, const Ref_1408C8A60& tNew, int nFor);
};

inline Source_1408C8A60* Bound(Owner_1408C8A60* p, const Source_1408C8A60& tFrom)
{
    if (p->bBound)
    {
        const TypeId_1408C8A60 tA = tFrom.pClass->GetType();
        const TypeId_1408C8A60 tB = p->tSource.pClass->GetType();
        if (tB.n != tA.n)
            return nullptr;
    }
    return &p->tSource;
}
inline Source_1408C8A60* BoundB(Owner_1408C8A60* p, const Source_1408C8A60& tFrom)
{
        const TypeId_1408C8A60 tA = tFrom.pClass->GetType();
        const TypeId_1408C8A60 tB = p->tSource.pClass->GetType();
        return tB.n != tA.n ? nullptr : &p->tSource;
}
inline bool Same(Owner_1408C8A60* p, const Source_1408C8A60& tFrom, Source_1408C8A60*& pMine)
{
    bool b = true;
    if (p->bBound)
    {
        const TypeId_1408C8A60 tA = tFrom.pClass->GetType();
        const TypeId_1408C8A60 tB = p->tSource.pClass->GetType();
        b = tB.n == tA.n;
    }
    pMine = &p->tSource;
    return b;
}
// Takes a value for this id. The first one binds the source and the value; later ones have to come from the same kind of
// source and be equal to what is bound.
// 0x00000001408C8A60
bool Owner_1408C8A60::sub_00000001408C8A60(Class0_1408C8A60* pFor, const Source_1408C8A60& tFrom, const Ref_1408C8A60& tNew, int nFor)
{
    if (nFor != nId)
        return false;
    if (bBound)
    {
        const TypeId_1408C8A60 tA = tFrom.pClass->GetType();
        const TypeId_1408C8A60 tB = tSource.pClass->GetType();
        if (tB.n != tA.n)
            return false;
    }
    const bool bTaken = Take(&tSource, pFor, tFrom, tNew);
    return bTaken ? Apply(tFrom, tNew) : bTaken;

}
