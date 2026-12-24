
struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// The inlined global allocator getter: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
struct Owned;
void sub_0000000140775140(void* pObject);   // 0x0000000140775140
// iblis: differs this caller passes the object in rcx; the definition is a jump thunk that forwards rcx unchanged

struct Pair_000000014154C730
{
    void* pFirst;                   // 0x00
    void* pSecond;                  // 0x08
};

extern Pair_000000014154C730* g_0000000142532510;   // 0x0000000142532510

// Releases both objects of the global pair through 0x140775140, then frees the pair to the global allocator.
// 0x000000014154C730
void sub_000000014154C730()
{
    Pair_000000014154C730* pPair = g_0000000142532510;
    if (!pPair)
        return;
    if (pPair->pFirst)
    {
        sub_0000000140775140(pPair->pFirst);
        pPair->pFirst = nullptr;
    }
    if (pPair->pSecond)
    {
        sub_0000000140775140(pPair->pSecond);
        pPair->pSecond = nullptr;
    }
    GetAllocator()->Free(pPair);
}
