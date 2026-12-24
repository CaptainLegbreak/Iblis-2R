#include <atomic>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;      // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags); // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct TypeId_1408CA090
{
    int nId;
};
extern TypeId_1408CA090 g_0000000141DCC0C4;   // 0x0000000141DCC0C4

class Typed_1408CA090
{
public:
    virtual void Slot00();
    virtual TypeId_1408CA090* GetType(TypeId_1408CA090* pType);   // 0x08
};

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;

    virtual void Slot08(); virtual void Slot10(); virtual void Slot18(); virtual void Slot20();
    virtual bool Accepts(Shared_00000001405A5060* pOther);   // 0x28
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;

    void Assign(const SharedRef_00000001405A5060& tOther)
    {
        Shared_00000001405A5060* p = tOther.pShared;
        if (p != pShared)
        {
            if (p)
                ++*(std::atomic<int>*)(&p->nRefs);
            Shared_00000001405A5060* pOld = pShared;
            pShared = p;
            if (pOld && ((*(std::atomic<int>*)(&pOld->nRefs))--) == 1)
            {
                pOld->Destroy(0);
                if (g_0000000141CF8068)
                    g_0000000141CF8068(pOld, 0);
                else
                    sub_0000000140771F10(pOld, 0);
            }
        }
    }
};

struct Head_1408CB060
{
    long long a;
    Typed_1408CA090* b;
};
struct Body_1408CB060
{
    char data[0x60];
};
struct Obj_1408CB060
{
    Head_1408CB060 tHead;                   // 0x00
    Body_1408CB060 tBody;                   // 0x10
};
Obj_1408CB060* sub_00000001408CB060(Obj_1408CB060* pThis, const Obj_1408CB060* pOther);   // 0x00000001408CB060

class Binder_1408CA090
{
public:
    virtual void Slot00(); virtual void Slot08(); virtual void Slot10();
    virtual bool Rebind(void* pContext, Obj_1408CB060* pCurrent, const Obj_1408CB060* pSource);   // 0x18
    virtual void Slot20(); virtual void Slot28(); virtual void Slot30(); virtual void Slot38();
    virtual void Slot40(); virtual void Slot48(); virtual void Slot50();
    virtual bool Apply(const Obj_1408CB060* pSource, const SharedRef_00000001405A5060* pShared);   // 0x58

    bool Bind(void* pContext, const Obj_1408CB060* pSource, const SharedRef_00000001405A5060* pShared, TypeId_1408CA090 tType);

    char pad008[0x1E0 - 0x8];
    bool bBound;                            // 0x1E0
    bool bUntyped;                          // 0x1E1
    char pad1E2[0x290 - 0x1E2];
    SharedRef_00000001405A5060 tShared;     // 0x290
    Obj_1408CB060 tSource;                  // 0x298
    int nType;                              // 0x308
};

inline Typed_1408CA090* Typed_GetObject_1408CA090(Obj_1408CB060* p) { return p->tHead.b; }

// 0x00000001408CA090
bool Binder_1408CA090::Bind(void* pContext, const Obj_1408CB060* pSource, const SharedRef_00000001405A5060* pShared, TypeId_1408CA090 tType)
{
    if (tType.nId != nType)
        return false;
    if (bBound)
    {
        pSource->tHead.b->GetType(&tType);
        TypeId_1408CA090 tMine;
        tSource.tHead.b->GetType(&tMine);
        if (tMine.nId != tType.nId)
            return false;
    }
    if (!tShared.pShared)
    {
        bBound = true;
        sub_00000001408CB060(&tSource, pSource);
        tShared.Assign(*pShared);
        tSource.tHead.b->GetType(&tType);
        bUntyped = (g_0000000141DCC0C4.nId == tType.nId ? tSource.tHead.b : nullptr) == nullptr;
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
