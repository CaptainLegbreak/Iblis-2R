struct Registry_140833240;

struct Listener_140833240
{
    void (*pfnCall)(void* pContext, Registry_140833240* pRegistry, unsigned int nEntity);
    void* pContext;
};

struct PackedVector_140833240
{
    unsigned int* pBegin;
    unsigned int* pEnd;

    unsigned int& back() { return pEnd[-1]; }
    unsigned int& operator[](unsigned long long n) { return pBegin[n]; }
    void pop_back() { --pEnd; }
};

struct Storage_140833240
{
    virtual void Slot0();
    virtual void SwapAndPop(unsigned int nPosition);
    unsigned int** ppSparse;                    // 0x08
    char aUnk10[0x10];
    PackedVector_140833240 tPacked;             // 0x20
    char aUnk30[0x20];
    Listener_140833240* pListenersBegin;        // 0x50
    Listener_140833240* pListenersEnd;          // 0x58
};

Storage_140833240* sub_00000001405AC330(Registry_140833240* pRegistry);   // 0x00000001405AC330

// Removes the entity's component: tells the listeners, swap-removes it from the sparse set, then lets the storage drop it.
// 0x0000000140833240
void sub_0000000140833240(Registry_140833240* pRegistry, unsigned int nEntity)
{
    Storage_140833240* pStorage = sub_00000001405AC330(pRegistry);
    Listener_140833240* pEnd = pStorage->pListenersEnd;
    for (Listener_140833240* p = pStorage->pListenersBegin; p != pEnd; ++p)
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
