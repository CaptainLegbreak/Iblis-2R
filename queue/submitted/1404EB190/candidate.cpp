// iblis: std:c++17
#define ENTT_PAGE_SIZE 1024
#include <entt/entity/storage.hpp>
#include <intrin.h>
#pragma intrinsic(_InterlockedExchangeAdd, _InterlockedCompareExchange)

enum class Entity : unsigned int {};

struct RefCount
{
    virtual ~RefCount();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long nUses;                             // 0x08
    long nWeaks;                            // 0x0C

    bool AddUse()
    {
        long n = nUses;
        while (n)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, n + 1, n);
            if (nOld == n)
                return true;
            n = nOld;
        }
        return false;
    }
    bool TryAddUse()
    {
        long n;
        do
        {
            n = nUses;
            if (!n)
                return false;
        } while (_InterlockedCompareExchange(&nUses, n + 1, n) != n);
        return true;
    }
};
struct SharedPtr_1400869B0;
// non-original: noalias on the callee, so that the object pointer read back is kept in a register
__declspec(noalias)  SharedPtr_1400869B0* sub_00000001400869B0(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pOther);   // 0x00000001400869B0
static inline int Decrement(long* p)
{
    // non-original: an empty loop; it gives the last component load the original's operand order
    for (int nOnce = 1; nOnce; --nOnce) {}
    const int n = _InterlockedExchangeAdd(p, -1);
    return n - 1;
}
template <class T> struct Shared
{
    T* pObject;                             // 0x00
    RefCount* pCounts;                      // 0x08

    Shared() : pObject(nullptr), pCounts(nullptr) {}
    Shared& operator=(Shared&& t)
    {
        sub_00000001400869B0(reinterpret_cast<SharedPtr_1400869B0*>(this), reinterpret_cast<SharedPtr_1400869B0*>(&t));
        return *this;
    }
    Shared(const Shared& t) : pObject(t.pObject), pCounts(t.pCounts)
    {
        if (pCounts && !pCounts->AddUse())
            pObject = nullptr;
    }
    __forceinline ~Shared()
    {
        RefCount* const p = pCounts;
        if (p && Decrement(&p->nUses) == 0)
        {
            p->Destroy();
            if (Decrement(&p->nWeaks) == 0)
                p->DeleteThis();
        }
    }
};
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0xA0];                     // 0x18

    String_1400357E0(const String_1400357E0&);
    ~String_1400357E0();
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    String_1400357E0& operator=(const String_1400357E0& s)
    {
        if (this != &s)
            assign(s.pData, s.nSize);
        return *this;
    }
};
struct Unit_1404EB190
{
    int nType;                              // 0x00
    int nClass;                             // 0x04
};
struct Unit_140067500;
struct Unit;
Unit* sub_0000000140067500(Unit_140067500* pUnit);   // 0x0000000140067500
Unit* PLAYER_GetWeaponForSkill(Unit* pUnit);   // 0x000000014023B720
struct Weapon_1404EB190
{
    char a00[0xD8];
    unsigned long long nGuid;               // 0xD8
};
struct Names_1404ABCE0
{
    String_1400357E0 sub_00000001404AE600(const Unit_1404EB190* pUnit);   // 0x00000001404AE600
};
Names_1404ABCE0* sub_00000001404ABCE0();   // 0x00000001404ABCE0

struct Object_1404EB190
{
    char a00[0xA8];
    Entity nEntity;                         // 0xA8
};

struct Owner_1404EB430
{
    char a00[1];

    Shared<Object_1404EB190> sub_00000001404EB430(unsigned long long nId, bool bFilter, int nUnused);   // 0x00000001404EB430
    String_1400357E0 sub_00000001404EB190(const Unit_1404EB190* pUnit);
};

struct Node_1404EB190
{
    Node_1404EB190* pNext;                  // 0x00
    int nKey;                               // 0x08
};
struct Map_1404EB190
{
    unsigned long long nBuckets;            // 0x00
    Node_1404EB190** ppBuckets;             // 0x08

    static unsigned long long Hash(unsigned long long n)
    {
        n ^= n >> 33;
        n *= 0xff51afd7ed558ccdull;
        n ^= n >> 33;
        n *= 0xc4ceb9fe1a85ec53ull;
        n ^= n >> 33;
        return n;
    }
    Node_1404EB190* Find(const int& nKey) const
    {
        const int n = nKey;
        if (!ppBuckets) return nullptr;
        Node_1404EB190** pp = &ppBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_1404EB190* p = *pp; p; p = *pp)
        {
            if (n == p->nKey)
                break;
            pp = &p->pNext;
        }
        return *pp;
    }
};
struct Component_1404EB190
{
    String_1400357E0 sName;                 // 0x00
    Map_1404EB190 tClasses;                 // 0xB8
    char aC8[0x10];
};
using Pool_1404EB190 = entt::basic_storage<Entity, Component_1404EB190>;
int sub_000000014052CAA0();   // 0x000000014052CAA0
struct PoolData_1404EB190
{
    char a00[0x20];
    Pool_1404EB190* pPool;
};
struct Registry_1404EB190
{
    PoolData_1404EB190* pBegin;             // 0x00
    PoolData_1404EB190* pEnd;               // 0x08

    unsigned long long size() const { return pEnd - pBegin; }
    const Pool_1404EB190* Assure() const
    {
        const unsigned int nIndex = sub_000000014052CAA0();
        return !(nIndex < size()) ? nullptr : pBegin[nIndex].pPool;
    }
    auto* TryGet(const Entity nEntity) const
    {
        const auto* const p = Assure();
        return p && p->contains(nEntity) ? &p->get(nEntity) : nullptr;
    }
};
struct World_1404EB190
{
    char a00[0x68];
    const Registry_1404EB190* pRegistry;    // 0x68
};
void* sub_000000014066B4D0();   // 0x000000014066B4D0

// The unit's name: what its class is called, or what the weapon in its owner's hand calls it.
// 0x00000001404EB190
String_1400357E0 Owner_1404EB430::sub_00000001404EB190(const Unit_1404EB190* pUnit)
{
    String_1400357E0 sName = sub_00000001404ABCE0()->sub_00000001404AE600(pUnit);
    if (pUnit && pUnit->nType == 3)
    {
        Unit* const pOwner = sub_0000000140067500(reinterpret_cast<Unit_140067500*>(const_cast<Unit_1404EB190*>(pUnit)));
        if (pOwner && reinterpret_cast<const Unit_1404EB190*>(pOwner)->nType == 0)
        {
            const Weapon_1404EB190* const pWeapon = reinterpret_cast<const Weapon_1404EB190*>(PLAYER_GetWeaponForSkill(pOwner));
            Shared<Object_1404EB190> tObject;
            if (pWeapon)
            {
                tObject = sub_00000001404EB430(pWeapon->nGuid, true, 0);   // non-original: 0 stands for a value that the callee never reads
                if (tObject.pObject)
                {
                    const Object_1404EB190* const pObject = tObject.pObject;
                    const World_1404EB190* const pWorld = static_cast<const World_1404EB190*>(sub_000000014066B4D0());
                    const Entity nEntity = pObject->nEntity;
                    const Component_1404EB190* const pComponent = pWorld->pRegistry->TryGet(nEntity);
                    if (pComponent && pComponent->tClasses.Find(pUnit->nClass) && pComponent->sName.nSize != 0)
                        sName = pComponent->sName;
                }
            }
        }
    }
    return sName;
}
