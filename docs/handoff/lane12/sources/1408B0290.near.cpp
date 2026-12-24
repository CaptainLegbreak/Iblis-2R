// EnTT: a view over two components, visited along its smaller pool; the other pool is asked for each entity.
struct ComponentA_1408B0290 { char aData[0x88]; };
struct ComponentB_1408B0290 { char aData[0x30]; };
typedef unsigned int Entity;

struct SparseSet_1408B0290
{
    void* pVtable;                          // 0x00
    Entity** ppPages;                       // 0x08
    Entity** ppPagesEnd;                    // 0x10
    Entity** ppPagesCapacity;               // 0x18
    Entity* pPacked;                        // 0x20
    Entity* pPackedEnd;                     // 0x28
    Entity* pPackedCapacity;                // 0x30

    unsigned long long Size() const { return pPackedEnd - pPacked; }
    static unsigned long long Page(Entity nEntity) { return (nEntity & 0xFFFFF) >> 8; }
    static unsigned long long Offset(Entity nEntity) { return nEntity & 0xFF; }
    bool Contains(Entity nEntity) const
    {
        const unsigned long long nPage = Page(nEntity);
        return nPage < (unsigned long long)(ppPagesEnd - ppPages) && ppPages[nPage] && (ppPages[nPage][Offset(nEntity)] & 0xFFFFF) != 0xFFFFF;
    }
    unsigned long long Index(Entity nEntity) const { return ppPages[Page(nEntity)][Offset(nEntity)]; }
};
template <class T> struct Storage_1408B0290 : SparseSet_1408B0290
{
    T* pItems;                              // 0x38

    T& Get(Entity nEntity) const { return pItems[Index(nEntity)]; }
};
struct Visitor_1408B0290;
void sub_0000000140906270(Visitor_1408B0290* pVisitor, Entity nEntity, ComponentA_1408B0290* pA, ComponentB_1408B0290* pB);   // 0x0000000140906270

struct View_1408B0290
{
    Storage_1408B0290<ComponentB_1408B0290>* pPoolB;   // 0x00
    Storage_1408B0290<ComponentA_1408B0290>* pPoolA;   // 0x08
    void* p10;
    const SparseSet_1408B0290* pView;       // 0x18

    void Each(Visitor_1408B0290* pVisitor) const;
};

// 0x00000001408B0290
void View_1408B0290::Each(Visitor_1408B0290* pVisitor) const
{
    if (pPoolA == pView && pView)
    {
        const auto* pPool = pPoolA;
        for (long long i = pPool->Size(); i; --i)
        {
            const Entity nEntity = pPool->pPacked[i - 1];
            if (pPoolB->Contains(nEntity))
                sub_0000000140906270(pVisitor, nEntity, &pPool->pItems[i - 1], &pPoolB->Get(nEntity));
        }
    }
    if (pPoolB == pView && pView)
    {
        const auto* pPool = pPoolB;
        for (long long i = pPool->Size(); i; --i)
        {
            const Entity nEntity = pPool->pPacked[i - 1];
            if (pPoolA->Contains(nEntity))
                sub_0000000140906270(pVisitor, nEntity, &pPoolA->Get(nEntity), &pPool->pItems[i - 1]);
        }
    }
}
