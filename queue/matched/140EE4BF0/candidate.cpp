#include <atomic>
struct Index_140EE4BF0
{
    int nValue;
};
extern int g_0000000141C48F60;   // 0x0000000141C48F60

// A counted object: deletes itself when its last holder lets go.
struct Counted_140EE4BF0
{
    virtual void Slot00();
    virtual void Delete();                  // 0x08
    std::atomic<int> nRefs;                // 0x08

    __forceinline void AddRef() { ++nRefs; }
    __forceinline void Release()
    {
        if (nRefs-- == 1)
            Delete();
    }
};

template<class T>
struct Ref_140EE4BF0
{
    T* p;

    __forceinline Ref_140EE4BF0() : p(nullptr) {}
    __forceinline Ref_140EE4BF0(T* pObject) : p(nullptr)
    {
        pObject->AddRef();
        T* pOld = p;
        p = pObject;
        if (pOld)
            pOld->Release();
    }
    __forceinline ~Ref_140EE4BF0()
    {
        if (p)
            p->Release();
    }
};

struct Owner_140EE4BF0;
struct Item_140EE4BF0
{
    char aPad00[0x60];
    Owner_140EE4BF0* pOwner;                        // 0x60

    void sub_0000000140EDE230(const Ref_140EE4BF0<Owner_140EE4BF0>& tOwner);   // 0x0000000140EDE230
};

struct Items_140EE4BF0
{
    Item_140EE4BF0** ppItems;                       // 0x00
    unsigned int nCount;                    // 0x08

    inline Index_140EE4BF0 Find(const Item_140EE4BF0* pItem) const
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            if (ppItems[i] == pItem)
            {
                Index_140EE4BF0 nFound;
                nFound.nValue = (int)i;
                return nFound;
            }
        }
        return (*(Index_140EE4BF0*)&g_0000000141C48F60);
    }
};

struct Owner_140EE4BF0 : Counted_140EE4BF0
{
    char aPad10[0x100];
    Items_140EE4BF0 tItems;                         // 0x110
};
void sub_000000014077B820();   // 0x000000014077B820

// The owner's list of items has changed: items of the old list that are no longer in it lose their owner,
// and those in the new one that belong to something else are given this owner.
// 0x0000000140EE4BF0
bool sub_0000000140EE4BF0(Owner_140EE4BF0* pOwner, const Items_140EE4BF0* pOld)
{
    for (unsigned int i = 0; i < pOld->nCount; ++i)
    {
        Item_140EE4BF0* pItem = pOld->ppItems[i];
        if (pItem && pItem->pOwner && pItem->pOwner == pOwner && pOwner->tItems.Find(pItem).nValue == (*(Index_140EE4BF0*)&g_0000000141C48F60).nValue)
            pItem->sub_0000000140EDE230(Ref_140EE4BF0<Owner_140EE4BF0>());
    }
    for (unsigned int i = 0; i < pOwner->tItems.nCount; ++i)
    {
        Item_140EE4BF0* pItem = pOwner->tItems.ppItems[i];
        if (pItem && pItem->pOwner != pOwner)
            pItem->sub_0000000140EDE230(Ref_140EE4BF0<Owner_140EE4BF0>(pOwner));
    }
    reinterpret_cast<void (*)(Owner_140EE4BF0*)>(sub_000000014077B820)(pOwner);
    return true;
}
