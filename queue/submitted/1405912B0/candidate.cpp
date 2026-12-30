#include <intrin.h>
#include <atomic>

// A shared object's reference counts.
struct RefCount_1405912B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C

    bool AddRefIfUsed()
    {
        int nCount;
        do
        {
            nCount = nUses;
            if (nCount == 0)
                return false;
        } while (_InterlockedCompareExchange((long*)&nUses, nCount + 1, nCount) != nCount);
        return true;
    }
};

struct Target_140592CE0;
struct WeakRef_1405912B0
{
    Target_140592CE0* pObject;              // 0x00
    RefCount_1405912B0* pRep;               // 0x08
};

struct Shared_1405912B0
{
    Target_140592CE0* pObject;              // 0x00
    RefCount_1405912B0* pRep;               // 0x08

    Shared_1405912B0() : pObject(nullptr), pRep(nullptr) {}
    bool Take(const WeakRef_1405912B0& t)
    {
        pRep = t.pRep;
        if (pRep)
        {
            if (pRep->AddRefIfUsed())
            {
                pObject = t.pObject;
                return true;
            }
            pRep = nullptr;
        }
        return false;
    }
    ~Shared_1405912B0()
    {
        if (pRep && pRep->nUses-- == 1)
        {
            RefCount_1405912B0* const p = pRep;
            p->Destroy();
            if (p->nWeaks.fetch_sub(1) - 1 == 0)
                pRep->DeleteThis();
        }
    }
};

struct Owner_14058E6A0
{
    unsigned long long a00[10];
};
void sub_0000000140592CE0(Owner_14058E6A0* pSwitch, bool bOn, Target_140592CE0** ppTarget, float fDuration);   // 0x0000000140592CE0

struct Entry_1405912B0
{
    int nId;                                // 0x00
    Owner_14058E6A0 tFirst;                  // 0x08
    Owner_14058E6A0 tSecond;                 // 0x58
    unsigned char aA8[0x18];
};
struct Owner_1405912B0
{
    Entry_1405912B0* pEntries;              // 0x00
    unsigned long long nEntries;            // 0x08
    unsigned char a10[0x308];
    WeakRef_1405912B0 pObject;              // 0x318

    void sub_00000001405912B0(const int* pId, bool bFlag, float fValue);
};

// Finds the entry with the id and updates both of its parts for the object, while the object is still alive.
// 0x00000001405912B0
void Owner_1405912B0::sub_00000001405912B0(const int* pId, bool bFlag, float fValue)
{
    Entry_1405912B0* pEntry = pEntries;
    Entry_1405912B0* pEnd = pEntry + nEntries;
    for (; pEntry != pEnd; ++pEntry)
    {
        if (pEntry->nId == *pId)
        {
            Shared_1405912B0 tLocked;
            if (!tLocked.Take(pObject))
                return;
            if (tLocked.pObject)
            {
                sub_0000000140592CE0(&pEntry->tFirst, bFlag, &tLocked.pObject, fValue);
                sub_0000000140592CE0(&pEntry->tSecond, bFlag, &tLocked.pObject, fValue);
            }
            return;
        }
    }
}
