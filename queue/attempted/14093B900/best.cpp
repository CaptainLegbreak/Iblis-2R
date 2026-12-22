#include <atomic>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;      // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags); // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct TypeId_14093B900
{
    int nId;
};
extern TypeId_14093B900 g_0000000141EBB498;   // 0x0000000141EBB498

class Typed_14093B900
{
public:
    virtual void Slot00();
    virtual TypeId_14093B900* GetType(TypeId_14093B900* pType);   // 0x08
};

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;

    virtual void Slot08(); virtual void Slot10(); virtual void Slot18(); virtual void Slot20();
    virtual bool Accepts(Shared_0000000140614050* pOther);   // 0x28
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;

    void Assign(const SharedRef_0000000140614050& tOther)
    {
        Shared_0000000140614050* p = tOther.pShared;
        if (p != pShared)
        {
            if (p)
                ++*(std::atomic<int>*)(&p->nRefs);
            Shared_0000000140614050* pOld = pShared;
            pShared = p;
            if (pOld && ((*(std::atomic<int>*)(&pOld->nRefs))--) == 1)
            {
                pOld->Destroy(0);
                if (g_0000000141DE7278)
                    g_0000000141DE7278(pOld, 0);
                else
                    sub_00000001407E3030(pOld, 0);
            }
        }
    }
};

struct Head_14093C8D0
{
    long long a;
    Typed_14093B900* b;
};
struct Body_14093C8D0
{
    char data[0x60];
};
struct Obj_14093C8D0
{
    Head_14093C8D0 tHead;                   // 0x00
    Body_14093C8D0 tBody;                   // 0x10
};
Obj_14093C8D0* sub_000000014093C8D0(Obj_14093C8D0* pThis, const Obj_14093C8D0* pOther);   // 0x000000014093C8D0

class Binder_14093B900
{
public:
    virtual void Slot00(); virtual void Slot08(); virtual void Slot10();
    virtual bool Rebind(void* pContext, Obj_14093C8D0* pCurrent, const Obj_14093C8D0* pSource);   // 0x18
    virtual void Slot20(); virtual void Slot28(); virtual void Slot30(); virtual void Slot38();
    virtual void Slot40(); virtual void Slot48(); virtual void Slot50();
    virtual bool Apply(const Obj_14093C8D0* pSource, const SharedRef_0000000140614050* pShared);   // 0x58

    bool Bind(void* pContext, const Obj_14093C8D0* pSource, const SharedRef_0000000140614050* pShared, TypeId_14093B900 tType);

    char pad008[0x1E0 - 0x8];
    bool bBound;                            // 0x1E0
    bool bUntyped;                          // 0x1E1
    char pad1E2[0x290 - 0x1E2];
    SharedRef_0000000140614050 tShared;     // 0x290
    Obj_14093C8D0 tSource;                  // 0x298
    int nType;                              // 0x308
};

inline Typed_14093B900* Typed_GetObject_14093B900(Obj_14093C8D0* p) { return p->tHead.b; }

// 0x000000014093B900
bool Binder_14093B900::Bind(void* pContext, const Obj_14093C8D0* pSource, const SharedRef_0000000140614050* pShared, TypeId_14093B900 tType)
{
    if (tType.nId != nType)
        return false;
    if (bBound)
    {
        pSource->tHead.b->GetType(&tType);
        TypeId_14093B900 tMine;
        tSource.tHead.b->GetType(&tMine);
        if (tMine.nId != tType.nId)
            return false;
    }
    if (!tShared.pShared)
    {
        bBound = true;
        sub_000000014093C8D0(&tSource, pSource);
        tShared.Assign(*pShared);
        tSource.tHead.b->GetType(&tType);
        bUntyped = (g_0000000141EBB498.nId == tType.nId ? tSource.tHead.b : nullptr) == nullptr;
    }
    else if (tShared.pShared != pShared->pShared)
    {
        if (!Rebind(pContext, &tSource, pSource))
            return false;
        if (!tShared.pShared->Accepts(pShared->pShared))
            return false;
    }
    return Apply(pSource, pShared);
}
