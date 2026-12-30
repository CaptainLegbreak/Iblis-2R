#include <intrin.h>
#include <atomic>
struct __declspec(novtable) RefObject_14078C970
{
    virtual void Slot0(int n);              // 0x00
    virtual void Destroy();                 // 0x08
    std::atomic<int> nRefs;                 // 0x08
};
__forceinline void AddRef_14078C970(RefObject_14078C970* p) { if (p) ++p->nRefs; }
__forceinline void Release_14078C970(RefObject_14078C970* p) { if (p && p->nRefs-- == 1) p->Destroy(); }
struct Ref_14078C970
{
    RefObject_14078C970* p;

    __forceinline Ref_14078C970() : p(nullptr) {}
    __forceinline ~Ref_14078C970() { Release_14078C970(p); }
    __forceinline bool operator==(const Ref_14078C970& t) const { return p == t.p; }
    __forceinline void Take(RefObject_14078C970* pNew)
    {
        AddRef_14078C970(pNew);
        RefObject_14078C970* const pOld = p;
        p = pNew;
        Release_14078C970(pOld);
    }
    __forceinline void Clear()
    {
        RefObject_14078C970* const pOld = p;
        if (pOld)
        {
            p = nullptr;
            Release_14078C970(pOld);
        }
    }
    __forceinline void operator=(const Ref_14078C970& t)
    {
        RefObject_14078C970* const pNew = t.p;
        if (pNew != p)
        {
            AddRef_14078C970(pNew);
            RefObject_14078C970* const pOld = p;
            p = pNew;
            Release_14078C970(pOld);
        }
    }
};

extern int g_0000000141C48F60;   // 0x0000000141C48F60
unsigned int sub_00000001407762A0(const void* key, unsigned int len, unsigned int seed);   // 0x00000001407762A0
struct Slot_14078C970
{
    int nKey;                               // 0x00
    int nIndex;                             // 0x04
};
extern Slot_14078C970 g_0000000141C490A8;   // 0x0000000141C490A8
struct Array_14078CCA0
{
    Ref_14078C970* data;                            // 0x00
    int size, capacity;

    void Erase(unsigned first, unsigned last);   // 0x000000014078CCA0
};
struct Index_14078C970 { int n; };
struct Table_14078C970;
struct Walk_14078C970
{
    __forceinline Walk_14078C970(const Table_14078C970& t, const Index_14078C970& tAt);
    Slot_14078C970* p;                              // 0x00
    Slot_14078C970* pEnd;                           // 0x08

    __forceinline Walk_14078C970() {}
    __forceinline Walk_14078C970(Slot_14078C970* a, Slot_14078C970* b) : p(a), pEnd(b) {}
    __forceinline Walk_14078C970(Slot_14078C970* a, unsigned int n, unsigned int nAll) : p(a + (n == g_0000000141C48F60 ? nAll : n)), pEnd(a + nAll) {}
    __forceinline void Next()
    {
        do
            ++p;
        while (p < pEnd && p->nIndex == g_0000000141C48F60);
    }
};
__forceinline unsigned int Hash_14078C970(int n) { return sub_00000001407762A0(&n, sizeof(n), sizeof(n)); }
struct Table_14078C970
{
    Slot_14078C970* pSlots;                         // 0x00
    unsigned int nSlots;                    // 0x08
    int nUsed;                              // 0x0C

    __forceinline unsigned int Find(int nKey) const
    {
        const unsigned int nMask = nSlots - 1;
        unsigned int nAt = sub_00000001407762A0(&nKey, sizeof(nKey), sizeof(nKey)) & nMask;
        for (unsigned int nProbe = 0; pSlots[nAt].nKey != nKey;)
        {
            if (pSlots[nAt].nIndex == g_0000000141C48F60 && pSlots[nAt].nKey != g_0000000141C490A8.nKey)
                return g_0000000141C48F60;
            ++nProbe;
            nAt = (nAt + nProbe) & nMask;
        }
        return nAt;
    }
    __forceinline unsigned int IndexOf(int nKey, unsigned int& nAt) const
    {
        const unsigned int nCount = nSlots;
        nAt = g_0000000141C48F60;
        if (nCount == 0)
            return g_0000000141C48F60;
        const unsigned int nMask = nCount - 1;
        nAt = sub_00000001407762A0(&nKey, sizeof(nKey), sizeof(nKey)) & nMask;
        for (unsigned int nProbe = 0; pSlots[nAt].nKey != nKey;)
        {
            if (pSlots[nAt].nIndex == g_0000000141C48F60 && pSlots[nAt].nKey != g_0000000141C490A8.nKey)
                return g_0000000141C48F60;
            ++nProbe;
            nAt = (nAt + nProbe) & nMask;
        }
        return pSlots[nAt].nIndex;
    }
    __forceinline bool Find2(int nKey, unsigned int& nAtOut, unsigned int& nIndexOut) const
    {
        const unsigned int nCount = nSlots;
        if (nCount == 0)
            return false;
        struct W_nMask_9 { unsigned int v; }; W_nMask_9 w_nMask; w_nMask.v = nCount - 1;
        unsigned int nAt = w_nMask.v & Hash_14078C970(nKey);
        { unsigned int nProbe = 0; if ( pSlots[nAt].nKey != nKey) do
        {
            if (pSlots[nAt].nIndex == g_0000000141C48F60 && pSlots[nAt].nKey != g_0000000141C490A8.nKey)
                return false;
            ++nProbe;
            nAt = (nAt + nProbe) & w_nMask.v;
            ;
        } while ( pSlots[nAt].nKey != nKey); }
        nIndexOut = pSlots[nAt].nIndex;
        if (nIndexOut == g_0000000141C48F60)
            return false;
        nAtOut = nAt;
        return nAt != g_0000000141C48F60;
    }
    __forceinline Slot_14078C970* First() const
    {
        unsigned int i = 0;
        for (; i < nSlots; ++i)
        {
            if (pSlots[i].nIndex != g_0000000141C48F60)
                break;
        }
        return nullptr;
    }
    __forceinline Index_14078C970 FirstUsed() const
    {
        Index_14078C970 t = *reinterpret_cast<const Index_14078C970*>(&g_0000000141C48F60);
        for (unsigned int i = 0; i < nSlots; ++i)
        {
            if (pSlots[i].nIndex != g_0000000141C48F60)
            {
                t.n = i;
                break;
            }
        }
        return t;
    }
};
__forceinline Walk_14078C970::Walk_14078C970(const Table_14078C970& t, const Index_14078C970& tAt)
{
    p = t.pSlots + (tAt.n == g_0000000141C48F60 ? t.nSlots : tAt.n);
    pEnd = t.pSlots + t.nSlots;
}
struct Item_14078C970
{
    char aUnknown00[0x10];
    int nId;                                // 0x10
    __forceinline const int& Id() const { return nId; }
};
struct Registry_14078C970
{
    char aUnknown00[0x18];
    Array_14078CCA0 tItems;                 // 0x18
    Table_14078C970 tTable;                         // 0x28
    char aUnknown38[0x18];
    unsigned int bKeepPlaces : 1;           // 0x50

    bool Remove(const Item_14078C970* pItem);
};
// Takes an item out; the places of the later ones move up unless places are to be kept.
// 0x000000014078C970
bool Registry_14078C970::Remove(const Item_14078C970* pItem)
{
    unsigned int nAt, nIndex;
    if (!tTable.Find2(pItem->nId, nAt, nIndex))
        return false;
    const bool bKeep = bKeepPlaces;
    if (bKeep)
        tItems.data[nIndex].Clear();
    else
        tItems.Erase(nIndex, nIndex + 1);
    tTable.pSlots[nAt] = g_0000000141C490A8;
    --tTable.nUsed;
    if (nIndex != g_0000000141C48F60 && !bKeep)
    {
        const Index_14078C970 tFirst = tTable.FirstUsed();
        auto v4_ = tTable.nSlots;
        Walk_14078C970 t = { tTable.pSlots + (tFirst.n == g_0000000141C48F60 ? v4_ : tFirst.n), tTable.pSlots + v4_ };
        for (; t.p != t.pEnd; t.Next())
        {
            if (t.p->nIndex != g_0000000141C48F60 && static_cast<unsigned int>(t.p->nIndex) > nIndex)
                --t.p->nIndex;
        }
    }
    return true;
}
