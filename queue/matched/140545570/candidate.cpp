// iblis: std:c++17
#include <intrin.h>
extern "C" int __iso_volatile_load32(const volatile int* pAddress);
#pragma intrinsic(__iso_volatile_load32)

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C

    long DecUse() { long n = _InterlockedExchangeAdd(&nUses, -1); return n - 1; }
    long DecWeak() { long n = _InterlockedExchangeAdd(&nWeaks, -1); return n - 1; }
    bool IncrefNz()
    {
        long nCount = __iso_volatile_load32(reinterpret_cast<volatile int*>(&nUses));
        while (nCount != 0)
        {
            const long nOld = _InterlockedCompareExchange(&nUses, nCount + 1, nCount);
            if (nOld == nCount)
                return true;
            nCount = nOld;
        }
        return false;
    }
};

struct SharedPtr_1405041F0
{
    void* pObject;                          // 0x00
    RefCount_00000001407D5F40* pRefCount;   // 0x08

    SharedPtr_1405041F0(const SharedPtr_1405041F0& tOther, int)   // locks: empty when it has expired
    {

        pObject = tOther.pObject;
        pRefCount = tOther.pRefCount;
        if (pRefCount && !pRefCount->IncrefNz())
            pObject = nullptr;
    }
    SharedPtr_1405041F0(const SharedPtr_1405041F0&);
    ~SharedPtr_1405041F0()
    {
        RefCount_00000001407D5F40* pCount = pRefCount;
        if (pCount && pCount->DecUse() == 0)
        {
            pCount->Destroy();
            if (pCount->DecWeak() == 0)
                pCount->DeleteThis();
        }
    }
};

struct Owner_1405041F0;
template<class T> struct Par_E { T n; __forceinline Par_E(T x) : n(x) {} };
void sub_00000001404DE9D0(Owner_1405041F0* pOwner, SharedPtr_1405041F0 tValue, void* pContext, Par_E<int> nIndex, unsigned short nFlags);   // 0x00000001404DE9D0
// iblis: differs the argument is passed as a small class

struct Record_140067400
{
    char a00[0xDA];
    unsigned char nMask;                    // 0xDA
    unsigned char nKind;                    // 0xDB
    char aDC[4];
};
Record_140067400* sub_0000000140067400(unsigned char nVersion, int nId);   // 0x0000000140067400

struct Unit_140545570
{
    int nType;                              // 0x00
    char a04[0x1B9];
    unsigned char nVersion;                 // 0x1BD
};
struct Node_140545570
{
    Node_140545570* pNext;                  // 0x00
    int nKey;                               // 0x08
    SharedPtr_1405041F0 tValue;             // 0x10
};
inline unsigned long long HashKey(unsigned int nKey)
{
    unsigned long long h = nKey;
    h = (h ^ (h >> 33)) * 0xFF51AFD7ED558CCDull;
    h = (h ^ (h >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return h ^ (h >> 33);
}
struct Map_140545570
{
    unsigned long long nBuckets;            // 0x00
    Node_140545570** ppBuckets;             // 0x08

    Node_140545570* Find(const unsigned int nKey) const
    {
        if (!ppBuckets)
            return nullptr;
        Node_140545570** ppLink = &ppBuckets[HashKey(nKey) & (nBuckets - 1)];
        for (Node_140545570* pNode = *ppLink; pNode; pNode = *ppLink)
        {
            if (nKey == (unsigned int)pNode->nKey)
                break;
            ppLink = &pNode->pNext;
        }
        return *ppLink;
    }
};
struct Game_140545570
{
    char a000[0xF58];
    Map_140545570 tEffects;                 // 0xF58
};
// What happened: a missile with its kind and its number.
struct Missile_140545570
{
    int nId;                                // 0x00
    int n04;                                // 0x04
    unsigned int nNumber;                   // 0x08
};
struct Holder_140545570
{
    void* p00;                              // 0x00
    Unit_140545570* pUnit;                  // 0x08
};
struct Event_140545570
{
    const Missile_140545570* pMissile;      // 0x00
    void* p08;                              // 0x08
    const Holder_140545570* pHolder;        // 0x10
};
struct Handler_140545570
{
    Game_140545570* pGame;                  // 0x00

    void sub_0000000140545570(const Event_140545570& tEvent) const;   // 0x0000000140545570
};

// Passes the effect of a missile on to the player or monster that it belongs to, with the mask and the kind from the missile's record.
// 0x0000000140545570
void Handler_140545570::sub_0000000140545570(const Event_140545570& tEvent) const
{
    const Missile_140545570* const pMissile = tEvent.pMissile;
    Unit_140545570* const pUnit = tEvent.pHolder->pUnit;
    if (!pUnit)
        return;
    const int nType = pUnit->nType;
    const bool bNeither = nType == 0 ? false : nType != 1;
    if (bNeither)
        return;
    const Node_140545570* const pNode = pGame->tEffects.Find(pMissile->nNumber);
    if (!pNode)
        return;
    int nMask = -1;
    unsigned short nKind = 0;
    const Record_140067400* const pRecord = sub_0000000140067400(pUnit->nVersion, pMissile->nId);
    if (pRecord)
    {
        nKind = pRecord->nKind;
        if (pRecord->nMask)
            nMask = pRecord->nMask;
    }
    // nullptr: the callee never reads it, and what the original passes is not known.
    sub_00000001404DE9D0(nullptr, SharedPtr_1405041F0(pNode->tValue, 0), pUnit, nMask, nKind);
}
