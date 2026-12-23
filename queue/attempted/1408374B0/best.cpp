extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// iblis: std:c++17
#include <atomic>

struct Resource_14058B720
{
    char pad00[0xC4];
    std::atomic<int> nRefs;                 // 0xC4
    unsigned char nState;                   // 0xC8
    bool IsReady() const { _ReadWriteBarrier(); const unsigned char n = nState; _ReadWriteBarrier(); return n == 4; }
};
void Release(Resource_14058B720* pShared);   // 0x000000014091C340
// iblis: differs it takes the object to release (rcx is set for the call here)

struct RefPtr
{
    Resource_14058B720* pShared;            // 0x00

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
    Resource_14058B720* operator->() const { return pShared; }
};

struct Lookup_14058B720
{
    RefPtr tShared;                         // 0x00
    bool bFlag;                             // 0x08
};
// The argument copy of a reference; the callee releases it.
struct Texture_1409541D0
{
    Resource_14058B720* p;                  // 0x00

    Texture_1409541D0(const RefPtr& t) : p(t.pShared)
    {
        if (p)
            p->nRefs.fetch_add(1);
    }
};
struct Owner_1409541D0
{
    void* p;                                // 0x00
};
void sub_00000001409541D0(Texture_1409541D0* pTexture, Owner_1409541D0* pOwner);   // 0x00000001409541D0
// iblis: differs both classes go by address; written out because the null owner sits in the home of an unused argument

struct Table_14058B720
{
    // noalias is non-original: the link saw that the lookup keeps no pointer to its result.
    __declspec(noalias) Lookup_14058B720 sub_00000001405AD0C0(void* pArg1, void* pArg2);   // 0x00000001405AD0C0
    RefPtr sub_000000014058B720(void* pArg1, void* pArg2, Owner_1409541D0 tNone);
};

__forceinline RefPtr Table_14058B720::sub_000000014058B720(void* pArg1, void* pArg2, Owner_1409541D0 tNone)
{
    const Lookup_14058B720 tFound = sub_00000001405AD0C0(pArg1, pArg2);
    if (!tFound.tShared.pShared)
        return RefPtr();
    if (!tFound.tShared.pShared->IsReady() && !tFound.bFlag)
    {
        tNone.p = nullptr;
        Texture_1409541D0 tCopy(tFound.tShared);
        sub_00000001409541D0(&tCopy, &tNone);
    }
    return tFound.tShared;
}

struct Instance_1415BB0D0
{
    char pad00000[0x164C8];
    Table_14058B720 tTable;                 // 0x164C8
};
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30

struct Vector3_140837680
{
    float x;
    float y;
    float z;
};
struct Component_140837680
{
    RefPtr tOwned;                          // 0x00
    Vector3_140837680 tValue;               // 0x08
    int nValue14;                           // 0x14
    int nCount;                             // 0x18
};
struct Registry_140590A60;
struct Registry_1408342B0;
Component_140837680* sub_0000000140837680(Registry_140590A60* pRegistry, unsigned int nEntity);   // 0x0000000140837680
void sub_0000000140833300(Registry_1408342B0* pRegistry, unsigned int nEntity);   // 0x0000000140833300

struct Array_1400AD4E0
{
    unsigned int* pData;                    // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Add(unsigned int n);
};
void sub_00000001400AD4E0(Array_1400AD4E0* pThis, unsigned long long nRequired);   // 0x00000001400AD4E0
__forceinline void Array_1400AD4E0::Add(unsigned int n)
{
    if (nSize == nCapacity)
        sub_00000001400AD4E0(this, nCapacity + 1);
    pData[nSize] = n;
    ++nSize;
}

struct Slot_1408374B0
{
    int nKey;                               // 0x00
    unsigned int nEntity;                   // 0x04
};
struct Owner_1408374B0
{
    void* p00;                              // 0x00
    void* pRegistry;                        // 0x08
    Slot_1408374B0* pData;                  // 0x10
    unsigned long long nSize;               // 0x18

    Slot_1408374B0* begin() { return pData; }
    Slot_1408374B0* end() { return pData + nSize; }
};
struct Update_1408374B0
{
    void* pName;                            // 0x000
    unsigned long long nNameLength;         // 0x008
    char pad010[0x100];
    Vector3_140837680 tValue;               // 0x110
    int nValue;                             // 0x11C
    bool bFlag;                             // 0x120
};
// The captures of the visitor.
struct Visitor_1408374B0
{
    Owner_1408374B0* pOwner;                // 0x00
    Slot_1408374B0** ppNext;                // 0x08
    Array_1400AD4E0** ppReady;              // 0x10

    void sub_00000001408374B0(int nKey, const Update_1408374B0& tUpdate) const;
};

struct Iter
{
    Slot_1408374B0* p;

    __forceinline bool operator!=(const Iter& t) const { return p != t.p; }
    __forceinline bool operator==(const Iter& t) const { return p == t.p; }
    __forceinline Iter& operator++() { ++p; return *this; }
};
__forceinline Iter Begin(const Owner_1408374B0* p) { return { p->pData }; }
__forceinline Iter End(const Owner_1408374B0* p) { return { p->pData + p->nSize }; }
__forceinline Iter FindFrom(const Owner_1408374B0* p, Iter tStart, int nKey)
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
// 0x00000001408374B0
void Visitor_1408374B0::sub_00000001408374B0(int nKey, const Update_1408374B0& tUpdate) const
{
    const Iter tFound = FindFrom(pOwner, Iter { *ppNext }, nKey);
    if (tFound == End(pOwner))
        return;
    Slot_1408374B0* const pFound = tFound.p;
    *ppNext = pFound;
    const unsigned int nEntity = pFound->nEntity;
    Component_140837680& tComponent = *sub_0000000140837680(static_cast<Registry_140590A60*>(pOwner->pRegistry), nEntity);
    Array_1400AD4E0** const ppList = ppReady;
    if (tUpdate.nNameLength)
    {
        tComponent.tOwned = sub_000000014085BA30()->tTable.sub_000000014058B720(tUpdate.pName, nullptr, Owner_1409541D0());
        tComponent.tValue = tUpdate.tValue;
        tComponent.nValue14 = tUpdate.nValue;
        tComponent.nCount = !tUpdate.bFlag;
        if (tComponent.tOwned->IsReady())
            (*ppList)->Add(nEntity);
    }
    else
        sub_0000000140833300(static_cast<Registry_1408342B0*>(pOwner->pRegistry), nEntity);
}
