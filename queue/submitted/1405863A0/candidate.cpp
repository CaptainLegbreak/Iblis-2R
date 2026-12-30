#include <intrin.h>
// The counts of a shared pointer.
struct Counts_1405863A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void FreeValue();               // 0x10
    virtual void FreeCounts();              // 0x18
    volatile long nRefs;                    // 0x08
    volatile long nWeakRefs;                // 0x0C

    __forceinline void Release()
    {
        if (_InterlockedExchangeAdd(&nRefs, -1) == 1)
        {
            FreeValue();
            const long nLeft = _InterlockedExchangeAdd(&nWeakRefs, -1);
            if (nLeft - 1 == 0)
                FreeCounts();
        }
    }
};
struct Node_1405863A0
{
    char pad00[0x10];
    unsigned int* pFirst;                   // 0x10
    unsigned long long nCount;              // 0x18
    unsigned int* begin() const { return pFirst; }
    unsigned int* end() const { return pFirst + nCount; }
};
struct NodePtr_1405863A0
{
    Node_1405863A0* p;                      // 0x00
    Counts_1405863A0* pCounts;              // 0x08

    NodePtr_1405863A0() : p(nullptr), pCounts(nullptr) {}
    NodePtr_1405863A0(const NodePtr_1405863A0& t);
    __forceinline void Swap(NodePtr_1405863A0& t)
    {
        Node_1405863A0* const pMine = p;
        p = t.p;
        t.p = pMine;
        Counts_1405863A0* const pMineCounts = pCounts;
        pCounts = t.pCounts;
        t.pCounts = pMineCounts;
    }
    __forceinline void Reset() { NodePtr_1405863A0 tEmpty; Swap(tEmpty); }
    __forceinline NodePtr_1405863A0& operator=(NodePtr_1405863A0&& t) { NodePtr_1405863A0 tNew; tNew.Swap(t); Swap(tNew); return *this; }
    __forceinline ~NodePtr_1405863A0()
    {
        if (pCounts)
            pCounts->Release();
    }
};
struct Instance_1407CCF60;
void sub_0000000140E80E20(Instance_1407CCF60* pInstance, bool b);   // 0x0000000140E80E20
// A thing in the scene that can be shown or hidden.
struct Visual_1405863A0
{
    char pad00[0x10];
    Instance_1407CCF60* pInstance;          // 0x10
    char pad18[0x04];
    bool bShown;                            // 0x1C

    __forceinline void Show(bool b)
    {
        bShown = b;
        Instance_1407CCF60*& r = pInstance;
        if (r)
            sub_0000000140E80E20(r, b);
    }
};
struct Component_1404DD2E0
{
    Visual_1405863A0* pNode;                      // 0x00
    char pad08[0x20];
    bool b28;                               // 0x28
    char pad29[0x07];
};
struct Filter_1408A8A20
{
    unsigned int nFlags;                    // 0x00
};
void sub_00000001408A8A20(Filter_1408A8A20* pFilter);   // 0x00000001408A8A20
struct Component_1404EDD10
{
    Filter_1408A8A20* pSource;              // 0x00
};
struct Registry_1404DA110;
struct Registry_1404CC7E0;
enum class Entity : unsigned int {};
Component_1404DD2E0* sub_00000001404DD2E0(Registry_1404DA110* pRegistry, Entity nEntity);   // 0x00000001404DD2E0
Component_1404EDD10* sub_00000001404EDD10(Registry_1404CC7E0* pRegistry, Entity nEntity);   // 0x00000001404EDD10
void* sub_000000014066B4D0();   // 0x000000014066B4D0

struct Slot_1405863A0
{
    NodePtr_1405863A0 pList;                      // 0x000
    char pad010[0x1C4];
    bool bUsed;                             // 0x1D4
    char pad1D5[0x13];
};
struct Global_140583CC0
{
    char pad0000[0x7ED8];
    Slot_1405863A0 aSlots[65];              // 0x7ED8
};
extern Global_140583CC0 g_0000000141D27930;   // 0x0000000141D27930

inline void SetFlags(Filter_1408A8A20* pFilter, unsigned int nFlags)
{
    if (pFilter->nFlags != nFlags)
    {
        pFilter->nFlags = nFlags;
        sub_00000001408A8A20(pFilter);
    }
}
// Hides what a slot shows and empties the slot.
// 0x00000001405863A0
void sub_00000001405863A0(int nSlot)
{
    if (nSlot < 0 || nSlot > 64)
        return;
    const int n = nSlot;
    if (!g_0000000141D27930.aSlots[n].pList.p)
        return;
    void* const pRegistry = sub_000000014066B4D0();
    for (const unsigned int nEntity : *g_0000000141D27930.aSlots[n].pList.p)
    {
        Component_1404EDD10* const pFiltered = sub_00000001404EDD10((Registry_1404CC7E0*)pRegistry, (Entity)nEntity);
        if (!pFiltered)
            continue;
        SetFlags(pFiltered->pSource, pFiltered->pSource->nFlags | 0x80000000);
        Component_1404DD2E0* const pComponent = sub_00000001404DD2E0((Registry_1404DA110*)pRegistry, (Entity)nEntity);
        if (pComponent && pComponent->b28)
            pComponent->pNode->Show(false);
    }
    g_0000000141D27930.aSlots[n].pList.Reset();
    g_0000000141D27930.aSlots[n].bUsed = false;
}
