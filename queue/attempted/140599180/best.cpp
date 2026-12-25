//
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" long _InterlockedCompareExchange(long volatile* pDest, long nNew, long nOld);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedCompareExchange, _InterlockedExchangeAdd)

// The reference counts of a shared object.
class __declspec(novtable) RefCount_140599180
{
public:
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
    virtual int GetDeleter() = 0;
    virtual void Destroy() = 0;
    virtual void DeleteThis() = 0;

    long nUses; // 0x08
    long nWeaks;   // 0x0C

    bool IncrementIfNonZero()
    {
        long nCount = nUses;
        while (nCount != 0)
        {
            const long nSeen = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nSeen == nCount)
                return true;
            nCount = nSeen;
        }
        return false;
    }
    void AddWeak() { _InterlockedExchangeAdd(&nWeaks, 1); }
    void ReleaseWeak()
    {
        if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
            DeleteThis();
    }
    void Release()
    {
        if (_InterlockedExchangeAdd(&nUses, -1) == 1)
        {
            Destroy();
            if (_InterlockedExchangeAdd(&nWeaks, -1) == 1)
                DeleteThis();
        }
    }
};

template <class T> struct SharedRef_140599180
{
    T* pObject;            // 0x00
    RefCount_140599180* pRefCount;   // 0x08

    SharedRef_140599180() : pObject(nullptr), pRefCount(nullptr) {}
    SharedRef_140599180(T* p, RefCount_140599180* c) : pObject(p), pRefCount(c) {}
    SharedRef_140599180(const SharedRef_140599180& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        if (pRefCount && !pRefCount->IncrementIfNonZero())
            pObject = nullptr;
    }
    SharedRef_140599180(SharedRef_140599180&& o) : pObject(o.pObject), pRefCount(o.pRefCount)
    {
        o.pObject = nullptr;
        o.pRefCount = nullptr;
    }
    T* operator->() const { return pObject; }
    ~SharedRef_140599180()
    {
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nUses, -1) == 1)
        {
            RefCount_140599180* const p = pRefCount;
            p->Destroy();
            const int nLeft = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (nLeft - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
};

struct Handle_14089E520
{
    void* pObject;                          // 0x00
    RefCount_140599180* pRep;               // 0x08

    Handle_14089E520() {}
    Handle_14089E520(const Handle_14089E520&);
    ~Handle_14089E520()
    {
        if (pRep)
            pRep->Release();
    }
};
struct Owner_1404EB430;
// The result's address stands second; the last argument is one that the callee never reads, and its value is not known.
Handle_14089E520* sub_00000001404EB430(Owner_1404EB430* pThis, Handle_14089E520* pResult, unsigned long long nId, bool bFilter);   // 0x00000001404EB430
struct SharedPtr_1400869B0;
__declspec(noalias) SharedPtr_1400869B0* sub_00000001400869B0(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pOther);   // 0x00000001400869B0
enum class Entity : unsigned int {};
struct Unit
{
    int dwUnitType;                   // 0x00
    char a04[0xD4];
    unsigned long long nId;                    // 0xD8
};
struct Animation_140599180
{
    char a00[0xA8];
    Entity nEntity;                            // 0xA8
};
typedef SharedRef_140599180<Animation_140599180> AnimationRef_140599180;
struct Context_1404D6780
{
    char unk0x00[0x20];
    Owner_1404EB430* pView;                    // 0x20
};
Context_1404D6780* sub_00000001404D6780();   // 0x00000001404D6780
Unit* PLAYER_GetWeaponForSkill(Unit* pUnit);   // 0x000000014023B720
struct Inventory;
void* sub_0000000140236970(Unit* pUnitArg);   // 0x0000000140236970
int sub_0000000140241570(Inventory* pInventory, Unit** ppItem, int* pBodyLoc, int* pLeft);   // 0x0000000140241570
struct Record_1404F9DF0
{
    char aData[0x40];
    char a40[0x90];
};
struct Registry_1404F9DF0;
struct RegistryRef_140599180
{
    Registry_1404F9DF0* p;                     // 0x00

    RegistryRef_140599180(Registry_1404F9DF0* q) : p(q) {}
};
Record_1404F9DF0* sub_00000001404F9DF0(RegistryRef_140599180 tRegistry, unsigned int nHandle);   // 0x00000001404F9DF0
// iblis: differs the argument is passed as a small class
void* sub_000000014066B4D0();   // 0x000000014066B4D0
struct Record_140596C30
{
    char aData[0x6B0];
};
struct Table_140596C30
{
    void* pVtbl;
    unsigned int** ppPages;                    // 0x08
    unsigned int** ppPagesEnd;                 // 0x10
    char _unk0x18[0x20];
    Record_140596C30* pRecords;                // 0x38

    bool Contains(const unsigned int n) const
    {
        const unsigned long long nPage = (n >> 8) & 0xFFF;
        return nPage < (unsigned long long)(ppPagesEnd - ppPages) && ppPages[nPage] && (ppPages[nPage][n & 0xFF] & 0xFFFFF) != 0xFFFFF;
    }
    Record_140596C30* TryGet(const unsigned int n) const { return Contains(n) ? &pRecords[ppPages[(n >> 8) & 0xFFF][n & 0xFF]] : nullptr; }
};
Table_140596C30* Assure(void* pOwner);   // 0x0000000140536F80
// The first argument is one that the callee never reads; its value is not known.
int sub_0000000140599B30(void* pUnused, Entity nEntity, Entity nWeapon, Record_140596C30* pRecord, void* pFirst, void* pSecond);   // 0x0000000140599B30

// The weapon that a player or a monster holds.
inline Unit* GetHeld1_140599180(Inventory* pInventory) { if (!pInventory) return nullptr; Unit* pItem; int nBodyLoc; int nLeft; if (!sub_0000000140241570(pInventory, &pItem, &nBodyLoc, &nLeft)) return nullptr; return pItem; }
inline Unit* GetHeld2_140599180(Inventory* pInventory) { Unit* pItem; int nBodyLoc; int nLeft; if (!pInventory || !sub_0000000140241570(pInventory, &pItem, &nBodyLoc, &nLeft)) return nullptr; return pItem; }
inline Unit* GetHeld3_140599180(Inventory* pInventory) { Unit* pItem; int nBodyLoc; int nLeft; if (pInventory && sub_0000000140241570(pInventory, &pItem, &nBodyLoc, &nLeft)) return pItem; return nullptr; }
inline Unit* GetHeld4_140599180(Inventory* pInventory) { if (pInventory) { Unit* pItem; int nBodyLoc; int nLeft; if (sub_0000000140241570(pInventory, &pItem, &nBodyLoc, &nLeft)) return pItem; } return nullptr; }
inline Unit* GetWeapon_140599180(Unit* pUnit)
{
    if (!pUnit)
        return nullptr;
    if (pUnit->dwUnitType == 0)
        return PLAYER_GetWeaponForSkill(pUnit);
    if (pUnit->dwUnitType == 1)
    {
        Inventory* const pInventory = static_cast<Inventory*>(sub_0000000140236970(pUnit)); Unit* pItem; int nBodyLoc; int nLeft; return !pInventory || !sub_0000000140241570(pInventory, &pItem, &nBodyLoc, &nLeft) ? nullptr : pItem;
    }
    return nullptr; 
}
inline Record_1404F9DF0* GetRecord_140599180(const Entity nEntity) { return sub_00000001404F9DF0(reinterpret_cast<Registry_1404F9DF0*>(static_cast<char*>(sub_000000014066B4D0()) + 0x68), (unsigned int)nEntity); }
inline void* GetSecondH(const AnimationRef_140599180& t) { return GetRecord_140599180(t->nEntity)->a40; }
inline char& GetSecondR(const AnimationRef_140599180& t) { return GetRecord_140599180(t->nEntity)->a40[0]; }
inline Entity EntityOf(const AnimationRef_140599180& t) { return t.pObject->nEntity; }
inline void* GetSecond_140599180(const Entity nEntity)
{
    return sub_00000001404F9DF0(reinterpret_cast<Registry_1404F9DF0*>(static_cast<char*>(sub_000000014066B4D0()) + 0x68), (unsigned int)nEntity)->a40;
}
struct Raw_140599180 { Handle_14089E520 t; };

inline void Assign(AnimationRef_140599180& t, Owner_1404EB430* pView, const Unit* pWeapon)
{
    Handle_14089E520 tFound;
    sub_00000001400869B0(reinterpret_cast<SharedPtr_1400869B0*>(&t), reinterpret_cast<SharedPtr_1400869B0*>(sub_00000001404EB430(pView, &tFound, pWeapon->nId, true)));
}
inline AnimationRef_140599180 Find1(Owner_1404EB430* pView, const Unit* pWeapon) { AnimationRef_140599180 t; if (pWeapon) Assign(t, pView, pWeapon); return t; }
inline AnimationRef_140599180 Find2(Owner_1404EB430* pView, const Unit* pWeapon) { if (!pWeapon) return AnimationRef_140599180(); AnimationRef_140599180 t; Assign(t, pView, pWeapon); return t; }
inline void Assign3(AnimationRef_140599180& t, Owner_1404EB430* pView, Unit* pUnit) { if (Unit* const p = GetWeapon_140599180(pUnit)) Assign(t, pView, p); }
inline AnimationRef_140599180 Find4(Owner_1404EB430* pView, Unit* pUnit) { Unit* const p = GetWeapon_140599180(pUnit); AnimationRef_140599180 t; if (p) Assign(t, pView, p); return t; }

// 0x0000000140599180
int sub_0000000140599180(Unit* pUnit, const AnimationRef_140599180& tFrom, const AnimationRef_140599180& tTo)
{
    void* const pRegistry = sub_000000014066B4D0();
    Owner_1404EB430* const pView = sub_00000001404D6780()->pView;
    Record_140596C30* const pRecord = Assure(pRegistry)->TryGet((unsigned int)tTo->nEntity);
    Record_1404F9DF0& t1 = *GetRecord_140599180(tFrom->nEntity);
    void* const pFirst = t1.a40;
    Record_1404F9DF0& t2 = *GetRecord_140599180(tTo->nEntity);
    void* const pSecond = t2.a40;
    const AnimationRef_140599180 tWeapon = Find1(pView, GetWeapon_140599180(pUnit));
    const Entity nWeapon = tWeapon.pObject ? tWeapon->nEntity : static_cast<Entity>(0xFFFFF);
    return sub_0000000140599B30(nullptr, tTo->nEntity, nWeapon, pRecord, pFirst, pSecond);
}
