// Ported by tools/clone_port.py from the verified 0x00000001407C3170 (sub_00000001407C3170): the same code once relocations are masked.
struct Registry_1407C3170;

struct Listener_1407C3170
{
    void (*pfnCall)(void* pContext, Registry_1407C3170* pRegistry, unsigned int nEntity);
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

struct Storage_1407C3170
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

Storage_1407C3170* Assure(Registry_1407C3170* pRegistry);   // 0x0000000140525150
// iblis: differs same accessor call with opaque pointer view; the verified prototype names the registry type.

// Removes the entity's component: tells the listeners, swap-removes it from the sparse set, then lets the storage drop it.
// 0x00000001405BB710
void sub_00000001405BB710(Registry_1407C3170* pRegistry, unsigned int nEntity)
{
    Storage_1407C3170* pStorage = Assure(pRegistry);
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
