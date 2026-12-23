#include <atomic>
struct Index_140F68F20
{
    int nValue;
};
extern int g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the invalid index is a one-member class; the compiler reads it again at every compare

// A counted object: deletes itself when its last holder lets go.
struct Counted_140F68F20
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
struct Ref_140F68F20
{
    T* p;

    __forceinline Ref_140F68F20() : p(nullptr) {}
    __forceinline Ref_140F68F20(T* pObject) : p(nullptr)
    {
        pObject->AddRef();
        T* pOld = p;
        p = pObject;
        if (pOld)
            pOld->Release();
    }
    __forceinline ~Ref_140F68F20()
    {
        if (p)
            p->Release();
    }
};

struct Owner_140F68F20;
struct Item_140F68F20
{
    char aPad00[0x60];
    Owner_140F68F20* pOwner;                        // 0x60

    void sub_0000000140F62560(const Ref_140F68F20<Owner_140F68F20>& tOwner);   // 0x0000000140F62560
};

struct Items_140F68F20
{
    Item_140F68F20** ppItems;                       // 0x00
    unsigned int nCount;                    // 0x08

    inline Index_140F68F20 Find(const Item_140F68F20* pItem) const
    {
        for (unsigned int i = 0; i < nCount; ++i)
        {
            if (ppItems[i] == pItem)
            {
                Index_140F68F20 nFound;
                nFound.nValue = (int)i;
                return nFound;
            }
        }
        return (*(Index_140F68F20*)&g_0000000141D38140);
    }
};

struct Owner_140F68F20 : Counted_140F68F20
{
    char aPad10[0x100];
    Items_140F68F20 tItems;                         // 0x110
};
void sub_00000001407EC940();   // 0x00000001407EC940

// The owner's list of items has changed: items of the old list that are no longer in it lose their owner,
// and those in the new one that belong to something else are given this owner.
// 0x0000000140F68F20
bool sub_0000000140F68F20(Owner_140F68F20* pOwner, const Items_140F68F20* pOld)
{
    for (unsigned int i = 0; i < pOld->nCount; ++i)
    {
        Item_140F68F20* pItem = pOld->ppItems[i];
        if (pItem && pItem->pOwner && pItem->pOwner == pOwner && pOwner->tItems.Find(pItem).nValue == (*(Index_140F68F20*)&g_0000000141D38140).nValue)
            pItem->sub_0000000140F62560(Ref_140F68F20<Owner_140F68F20>());
    }
    for (unsigned int i = 0; i < pOwner->tItems.nCount; ++i)
    {
        Item_140F68F20* pItem = pOwner->tItems.ppItems[i];
        if (pItem && pItem->pOwner != pOwner)
            pItem->sub_0000000140F62560(Ref_140F68F20<Owner_140F68F20>(pOwner));
    }
    reinterpret_cast<void (*)(Owner_140F68F20*)>(sub_00000001407EC940)(pOwner);
    return true;
}
