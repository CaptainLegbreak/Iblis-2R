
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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined global allocator getter: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}
struct Owned;
void sub_00000001407E6260(void* pObject);   // 0x00000001407E6260
// iblis: differs this caller passes the object in rcx; the definition is a jump thunk that forwards rcx unchanged

struct Pair_00000001415DAF50
{
    void* pFirst;                   // 0x00
    void* pSecond;                  // 0x08
};

extern Pair_00000001415DAF50* g_0000000142622078;   // 0x0000000142622078

// Releases both objects of the global pair through 0x1407E6260, then frees the pair to the global allocator.
// 0x00000001415DAF50
void sub_00000001415DAF50()
{
    Pair_00000001415DAF50* pPair = g_0000000142622078;
    if (!pPair)
        return;
    if (pPair->pFirst)
    {
        sub_00000001407E6260(pPair->pFirst);
        pPair->pFirst = nullptr;
    }
    if (pPair->pSecond)
    {
        sub_00000001407E6260(pPair->pSecond);
        pPair->pSecond = nullptr;
    }
    GetAllocator()->Free(pPair);
}
