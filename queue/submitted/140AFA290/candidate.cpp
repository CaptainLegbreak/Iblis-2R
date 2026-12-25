#include <new>
#include <string.h>
struct Range_140AFA290
{
    unsigned long long nStart;              // 0x00
    unsigned int nSize;                     // 0x08

    unsigned long long End() const { return nStart + nSize; }
};
struct Edge_140AFA290
{
    unsigned long long nKey;                // 0x00
    int nDelta;                             // 0x08

    Edge_140AFA290() { nKey = 0; nDelta = 0; }
    Edge_140AFA290(unsigned long long n, int d) : nKey(n), nDelta(d) {}
};
struct Allocator_140AFA290
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);   // 0x08
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);       // 0x20
};
struct Metrics_140AFA290;
void sub_0000000140AEF300(Metrics_140AFA290* pMetrics, const void* pUnused, const char* szName, unsigned int nUnused, float fValue);   // 0x0000000140AEF300
// iblis: differs this unit's own types for the same values
struct KeyState_140AFA290
{
    Allocator_140AFA290* pAllocator;                // 0x00
    Metrics_140AFA290* pMetrics;                    // 0x08
    bool bResident;                         // 0x10
    Range_140AFA290 tRange;                         // 0x18
    unsigned long long aInline[32];         // 0x28
    Edge_140AFA290* pEdges;                         // 0x128
    unsigned int nEdges;                    // 0x130
    unsigned int nCapacity;                 // 0x134

    Edge_140AFA290* NewArray(unsigned long long nNew)
    {
        unsigned long long* const pBlock = (unsigned long long*)pAllocator->Allocate(nNew * sizeof(Edge_140AFA290) + 8, 8);
        if (pBlock == nullptr)
            return nullptr;
        *pBlock = nNew;
        Edge_140AFA290* const pNew = (Edge_140AFA290*)(pBlock + 1);
        for (unsigned long long i = 0; i < nNew; ++i)
            new (pNew + i) Edge_140AFA290;
        return pNew;
    }
    static void DeleteArray(Allocator_140AFA290* pFrom, Edge_140AFA290* p)
    {
        if (p != nullptr)
            pFrom->Free((unsigned long long*)p - 1);
    }
    void Grow()
    {
        const unsigned int nNew = nCapacity * 2;
        Edge_140AFA290* const pNew = NewArray(nNew);
        memcpy(pNew, pEdges, sizeof(Edge_140AFA290) * (unsigned long long)nEdges);
        if (pEdges != (Edge_140AFA290*)aInline)
            DeleteArray(pAllocator, pEdges);
        pEdges = pNew;
        nCapacity = nNew;
    }
    void sub_0000000140AFA430();   // 0x0000000140AFA430
    void sub_0000000140AFA290(const Range_140AFA290* pRange, bool bAdd);   // 0x0000000140AFA290
};

// Notes the two edges of a range that becomes resident or stops being so; in the second case the edges are merged at once.
// 0x0000000140AFA290
void KeyState_140AFA290::sub_0000000140AFA290(const Range_140AFA290* pRange, bool bAdd)
{
    if (nEdges + 1 >= nCapacity)
    {
        sub_0000000140AEF300(pMetrics, nullptr, "dynamic_container.key_state.grew_update_buffer", 0, 1.0f);
        Grow();
    }
    const int nDelta = bAdd ? 1 : 0xC0000000;
    new (&pEdges[nEdges++]) Edge_140AFA290(pRange->nStart, nDelta);
    new (&pEdges[nEdges++]) Edge_140AFA290(pRange->End(), -nDelta);
    if (!bAdd)
        sub_0000000140AFA430();
}
