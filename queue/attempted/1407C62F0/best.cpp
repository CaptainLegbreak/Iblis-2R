extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// iblis: std:c++17
#include <atomic>

struct Resource_14051CD50
{
    char pad00[0xC4];
    std::atomic<int> nRefs;                 // 0xC4
    unsigned char nState;                   // 0xC8
    bool IsReady() const { _ReadWriteBarrier(); const unsigned char n = nState; _ReadWriteBarrier(); return n == 4; }
};
void Release(Resource_14051CD50* pShared);   // 0x00000001408AAD30
// iblis: differs it takes the object to release (rcx is set for the call here)

struct RefPtr
{
    Resource_14051CD50* pShared;            // 0x00

    RefPtr() : pShared(nullptr) {}
    RefPtr& operator=(RefPtr&& t)
    {
        if (pShared > 0)
            Release(pShared);
        pShared = t.pShared;
        t.pShared = nullptr;
        return *this;
    }
    RefPtr(const RefPtr& t) : pShared(t.pShared)
    {
        if (pShared > 0)
            pShared->nRefs.fetch_add(1);
    }
    ~RefPtr()
    {
        if (pShared > 0)
            Release(pShared);
    }
    Resource_14051CD50* operator->() const { return pShared; }
};

struct Lookup_14051CD50
{
    RefPtr tShared;                         // 0x00
    bool bFlag;                             // 0x08
};
// The argument copy of a reference; the callee releases it.
struct Texture_1408E14C0
{
    Resource_14051CD50* p;                  // 0x00

    Texture_1408E14C0(const RefPtr& t) : p(t.pShared)
    {
        if (p)
            p->nRefs.fetch_add(1);
    }
};
struct Owner_1408E14C0
{
    void* p;                                // 0x00
};
void sub_00000001408E14C0(Texture_1408E14C0* pTexture, Owner_1408E14C0* pOwner);   // 0x00000001408E14C0
// iblis: differs both classes go by address; written out because the null owner sits in the home of an unused argument

struct Table_14051CD50
{
    // noalias is non-original: the link saw that the lookup keeps no pointer to its result.
    __declspec(noalias) Lookup_14051CD50 sub_000000014053E790(void* pArg1, void* pArg2);   // 0x000000014053E790
    RefPtr sub_000000014051CD50(void* pArg1, void* pArg2, Owner_1408E14C0 tNone);
};

__forceinline RefPtr Table_14051CD50::sub_000000014051CD50(void* pArg1, void* pArg2, Owner_1408E14C0 tNone)
{
    const Lookup_14051CD50 tFound = sub_000000014053E790(pArg1, pArg2);
    if (!tFound.tShared.pShared)
        return RefPtr();
    if (!tFound.tShared.pShared->IsReady() && !tFound.bFlag)
    {
        tNone.p = nullptr;
        Texture_1408E14C0 tCopy(tFound.tShared);
        sub_00000001408E14C0(&tCopy, &tNone);
    }
    return tFound.tShared;
}

struct Instance_14152C930
{
    char pad00000[0x164C8];
    Table_14051CD50 tTable;                 // 0x164C8
};
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880

struct Vector3_1407C64C0
{
    float x;
    float y;
    float z;
};
struct Component_1407C64C0
{
    RefPtr tOwned;                          // 0x00
    Vector3_1407C64C0 tValue;               // 0x08
    int nValue14;                           // 0x14
    int nCount;                             // 0x18
};
struct Registry_140522090;
struct Registry_1407C3170;
Component_1407C64C0* sub_00000001407C64C0(Registry_140522090* pRegistry, unsigned int nEntity);   // 0x00000001407C64C0
void sub_00000001407C21C0(Registry_1407C3170* pRegistry, unsigned int nEntity);   // 0x00000001407C21C0

struct Array_14009C760
{
    unsigned int* pData;                    // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Add(unsigned int n);
};
void sub_000000014009C760(Array_14009C760* pThis, unsigned long long nRequired);   // 0x000000014009C760
__forceinline void Array_14009C760::Add(unsigned int n)
{
    if (nSize == nCapacity)
        sub_000000014009C760(this, nCapacity + 1);
    pData[nSize] = n;
    ++nSize;
}

struct Slot_1407C62F0
{
    int nKey;                               // 0x00
    unsigned int nEntity;                   // 0x04
};
struct Owner_1407C62F0
{
    void* p00;                              // 0x00
    void* pRegistry;                        // 0x08
    Slot_1407C62F0* pData;                  // 0x10
    unsigned long long nSize;               // 0x18

    Slot_1407C62F0* begin() { return pData; }
    Slot_1407C62F0* end() { return pData + nSize; }
};
struct Update_1407C62F0
{
    void* pName;                            // 0x000
    unsigned long long nNameLength;         // 0x008
    char pad010[0x100];
    Vector3_1407C64C0 tValue;               // 0x110
    int nValue;                             // 0x11C
    bool bFlag;                             // 0x120
};
// The captures of the visitor.
struct Visitor_1407C62F0
{
    Owner_1407C62F0* pOwner;                // 0x00
    Slot_1407C62F0** ppNext;                // 0x08
    Array_14009C760** ppReady;              // 0x10

    void sub_00000001407C62F0(int nKey, const Update_1407C62F0& tUpdate) const;
};

struct Iter
{
    Slot_1407C62F0* p;

    __forceinline bool operator!=(const Iter& t) const { return p != t.p; }
    __forceinline bool operator==(const Iter& t) const { return p == t.p; }
    __forceinline Iter& operator++() { ++p; return *this; }
};
__forceinline Iter Begin(const Owner_1407C62F0* p) { return { p->pData }; }
__forceinline Iter End(const Owner_1407C62F0* p) { return { p->pData + p->nSize }; }
__forceinline Iter FindFrom(const Owner_1407C62F0* p, Iter tStart, int nKey)
{
    for (Iter i = tStart; i != End(p); ++i)
    {
        if (i.p->nKey == nKey)
            return i;
    }
    for (Iter i = Begin(p); i != tStart; ++i)
    {
        if (i.p->nKey == nKey)
            return i;
    }
    return End(p);
}

// Gives the entity of a key its new texture and values, or takes its component away when there is no name; the search
// starts where the last one ended. Entities whose texture is ready go on the list.
// 0x00000001407C62F0
void Visitor_1407C62F0::sub_00000001407C62F0(int nKey, const Update_1407C62F0& tUpdate) const
{
    const Iter tFound = FindFrom(pOwner, Iter { *ppNext }, nKey);
    if (tFound == End(pOwner))
        return;
    Slot_1407C62F0* const pFound = tFound.p;
    *ppNext = pFound;
    const unsigned int nEntity = pFound->nEntity;
    Component_1407C64C0& tComponent = *sub_00000001407C64C0(static_cast<Registry_140522090*>(pOwner->pRegistry), nEntity);
    Array_14009C760** const ppList = ppReady;
    if (tUpdate.nNameLength)
    {
        tComponent.tOwned = sub_00000001407EA880()->tTable.sub_000000014051CD50(tUpdate.pName, nullptr, Owner_1408E14C0());
        tComponent.tValue = tUpdate.tValue;
        tComponent.nValue14 = tUpdate.nValue;
        tComponent.nCount = !tUpdate.bFlag;
        if (tComponent.tOwned->IsReady())
            (*ppList)->Add(nEntity);
    }
    else
        sub_00000001407C21C0(static_cast<Registry_1407C3170*>(pOwner->pRegistry), nEntity);
}
