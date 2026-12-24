struct Registry_14053DA00;

struct Listener_1407C2100
{
    void (*pfnCall)(void* pContext, Registry_14053DA00* pRegistry, unsigned int nEntity);
    void* pContext;
};

struct PackedVector_1407C2100
{
    unsigned int* pBegin;
    unsigned int* pEnd;

    unsigned int& back() { return pEnd[-1]; }
    unsigned int& operator[](unsigned long long n) { return pBegin[n]; }
    void pop_back() { --pEnd; }
};

struct Pool_14053DA00
{
    virtual void Slot0();
    virtual void SwapAndPop(unsigned int nPosition);
    unsigned int** ppSparse;                    // 0x08
    char aUnk10[0x10];
    PackedVector_1407C2100 tPacked;             // 0x20
    char aUnk30[0x20];
    Listener_1407C2100* pListenersBegin;        // 0x50
    Listener_1407C2100* pListenersEnd;          // 0x58
};

struct Registry_14053DA00
{
    Pool_14053DA00& Assure();   // 0x000000014053DA00
};

// Removes the entity's component: tells the listeners, swap-removes it from the sparse set, then lets the storage drop it.
// 0x00000001407C2100
void sub_00000001407C2100(Registry_14053DA00* pRegistry, unsigned int nEntity)
{
    Pool_14053DA00* pStorage = (&pRegistry->Assure());
    Listener_1407C2100* pEnd = pStorage->pListenersEnd;
    for (Listener_1407C2100* p = pStorage->pListenersBegin; p != pEnd; ++p)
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
