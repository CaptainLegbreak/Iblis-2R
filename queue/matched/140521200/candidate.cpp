// Ported by tools/clone_port.py from the verified 0x00000001407C3170 (sub_00000001407C3170): the same code once relocations are masked.
struct Registry_140173C70;

struct Listener_1407C3170
{
    void (*pfnCall)(void* pContext, Registry_140173C70* pRegistry, unsigned int nEntity);
    void* pContext;
};

struct PackedVector_1407C3170
{
    unsigned int* pBegin;
    unsigned int* pEnd;

    unsigned int& back() { return pEnd[-1]; }
    unsigned int& operator[](unsigned long long n) { return pBegin[n]; }
    void pop_back() { --pEnd; }
};

struct Pool_140173C70
{
    virtual void Slot0();
    virtual void SwapAndPop(unsigned int nPosition);
    unsigned int** ppSparse;                    // 0x08
    char aUnk10[0x10];
    PackedVector_1407C3170 tPacked;             // 0x20
    char aUnk30[0x38];
    Listener_1407C3170* pListenersBegin;        // 0x68
    Listener_1407C3170* pListenersEnd;          // 0x70
};

struct Registry_140173C70
{
    Pool_140173C70& sub_0000000140520FF0();   // 0x0000000140520FF0
};

// Removes the entity's component: tells the listeners, swap-removes it from the sparse set, then lets the storage drop it.
// 0x0000000140521200
void sub_0000000140521200(Registry_140173C70* pRegistry, unsigned int nEntity)
{
    Pool_140173C70* pStorage = (&pRegistry->sub_0000000140520FF0());
    Listener_1407C3170* pEnd = pStorage->pListenersEnd;
    for (Listener_1407C3170* p = pStorage->pListenersBegin; p != pEnd; ++p)
        p->pfnCall(p->pContext, pRegistry, nEntity);
    unsigned int* pSlot = &pStorage->ppSparse[(nEntity >> 8) & 0xFFF][nEntity & 0xFF];
    unsigned int nPosition = *pSlot;
    unsigned int nLast = pStorage->tPacked.back();
    pStorage->ppSparse[(nLast >> 8) & 0xFFF][nLast & 0xFF] = nPosition;
    pStorage->tPacked[nPosition] = nLast;
    *pSlot = 0xFFFFF;
    pStorage->tPacked.pop_back();
    pStorage->SwapAndPop(nPosition);
}
