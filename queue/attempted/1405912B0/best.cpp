#include <atomic>

// The shared pointer's control block.
struct RefCount_1405912B0
{
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Destroy();                 // 0x10
    virtual void DeleteThis();              // 0x18
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C

    // Takes a use, unless there are none left.
    bool Lock()
    {
        int nCount;
        do
        {
            nCount = nUses.load();
            if (nCount == 0)
                return false;
        } while (!nUses.compare_exchange_strong(nCount, nCount + 1));
        return true;
    }
};

struct Object_1405912B0;
struct WeakPtr_1405912B0
{
    Object_1405912B0* pObject;              // 0x00
    RefCount_1405912B0* pRefCount;          // 0x08
};
struct SharedPtr_1405912B0
{
    Object_1405912B0* pObject;
    RefCount_1405912B0* pRefCount;

    SharedPtr_1405912B0() : pObject(nullptr), pRefCount(nullptr) {}

    // Takes a use of the weak pointer's object, if it is still alive.
    bool Lock(const WeakPtr_1405912B0& tWeak)
    {
        pRefCount = tWeak.pRefCount;
        if (pRefCount && pRefCount->Lock())
        {
            pObject = tWeak.pObject;
            return true;
        }
        return false;
    }
    void Release()
    {
        if (pRefCount && pRefCount->nUses.fetch_sub(1) == 1)
        {
            RefCount_1405912B0* pRef = pRefCount;
            pRef->Destroy();
            if (pRef->nWeaks.fetch_sub(1) - 1 == 0)
                pRefCount->DeleteThis();
        }
    }
};

struct Part_140592CE0
{
    unsigned long long a00[10];
};
void sub_0000000140592CE0(Part_140592CE0* pPart, bool bFlag, const SharedPtr_1405912B0* ppObject, float fValue);   // 0x0000000140592CE0

struct Entry_1405912B0
{
    int nId;                                // 0x00
    Part_140592CE0 tFirst;                  // 0x08
    Part_140592CE0 tSecond;                 // 0x58
    unsigned char aA8[0x18];
};
struct Owner_1405912B0
{
    Entry_1405912B0* pEntries;              // 0x00
    unsigned long long nEntries;            // 0x08
    unsigned char a10[0x308];
    WeakPtr_1405912B0 pObject;              // 0x318

    void Update(const int* pId, bool bFlag, float fValue);
};

// Finds the entry with the id and updates both of its parts for the object, while the object is still alive.
// 0x00000001405912B0
void Owner_1405912B0::Update(const int* pId, bool bFlag, float fValue)
{
    Entry_1405912B0* pEntry = pEntries;
    Entry_1405912B0* pEnd = pEntry + nEntries;
    for (; pEntry != pEnd; ++pEntry)
    {
        if (pEntry->nId == *pId)
        {
            SharedPtr_1405912B0 pLocked;
            if (!pLocked.Lock(pObject))
                return;
            if (pLocked.pObject)
            {
                sub_0000000140592CE0(&pEntry->tFirst, bFlag, &pLocked, fValue);
                sub_0000000140592CE0(&pEntry->tSecond, bFlag, &pLocked, fValue);
            }
            pLocked.Release();
            return;
        }
    }
}
