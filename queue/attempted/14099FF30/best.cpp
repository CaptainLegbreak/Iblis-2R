struct GlobalAllocator_14099FF30
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0
struct Capacity_14099FF30
{
    unsigned long long nCapacity : 63;
    unsigned long long bNotOwned : 1;
};
extern Capacity_14099FF30 g_0000000141E527B8;   // 0x0000000141E527B8
// iblis: differs the capacity word is a 63-bit count with a not-owned flag in the top bit
// 0x000000014099FF30
void* sub_000000014099FF30(void* pUnused, unsigned long long nMinimum)
{
    unsigned long long nCapacity = g_0000000141E527B8.nCapacity / 2 + g_0000000141E527B8.nCapacity;
    if (nCapacity < nMinimum)
        nCapacity = nMinimum;
    g_0000000141E527B8.nCapacity = nCapacity;
    unsigned long long nSize = nCapacity * 0x150;
    if (!nSize)
        return nullptr;
    return reinterpret_cast<GlobalAllocator_14099FF30*>(&g_0000000141D0CEA0)->Alloc(nSize, 16);
}
