// Ported by tools/clone_port.py from the verified 0x00000001408342B0 (sub_00000001408342B0): the same code once relocations are masked.
struct Registry_1408342B0;

struct Listener_1408342B0
{
    void (*pfnCall)(void* pContext, Registry_1408342B0* pRegistry, unsigned int nEntity);
    void* pContext;
};

struct PackedVector_1408342B0
{
    unsigned int* pBegin;
    unsigned int* pEnd;

    unsigned int& back() { return pEnd[-1]; }
    unsigned int& operator[](unsigned long long n) { return pBegin[n]; }
    void pop_back() { --pEnd; }
};

struct Storage_1408342B0
{
    virtual void Slot0();
    virtual void SwapAndPop(unsigned int nPosition);
    unsigned int** ppSparse;                    // 0x08
    char aUnk10[0x10];
    PackedVector_1408342B0 tPacked;             // 0x20
    char aUnk30[0x38];
    Listener_1408342B0* pListenersBegin;        // 0x68
    Listener_1408342B0* pListenersEnd;          // 0x70
};

Storage_1408342B0* sub_00000001405A6DB0(Registry_1408342B0* pRegistry);   // 0x00000001405A6DB0
// iblis: differs same accessor call with opaque pointer view; the verified prototype names the registry type.

// Removes the entity's component: tells the listeners, swap-removes it from the sparse set, then lets the storage drop it.
// 0x000000014062B350
void sub_000000014062B350(Registry_1408342B0* pRegistry, unsigned int nEntity)
{
    Storage_1408342B0* pStorage = sub_00000001405A6DB0(pRegistry);
    Listener_1408342B0* pEnd = pStorage->pListenersEnd;
    for (Listener_1408342B0* p = pStorage->pListenersBegin; p != pEnd; ++p)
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
