// Ported by tools/clone_port.py from the verified 0x00000001407B78F0 (sub_00000001407B78F0): the same code once relocations are masked.
struct Registry_1407B78F0;

struct Listener_1407B78F0
{
    void (*pfnCall)(void* pContext, Registry_1407B78F0* pRegistry, unsigned int nEntity);
    void* pContext;
};

struct Storage_1407B78F0
{
    void* pVtbl;                                // 0x00
    unsigned int** ppSparseBegin;               // 0x08
    unsigned int** ppSparseEnd;                 // 0x10
    char aUnk18[0x20];
    Listener_1407B78F0* pConstructBegin;        // 0x38
    Listener_1407B78F0* pConstructEnd;          // 0x40
    char aUnk48[0x20];
    Listener_1407B78F0* pUpdateBegin;           // 0x68
    Listener_1407B78F0* pUpdateEnd;             // 0x70

    bool Contains(unsigned int nEntity) const
    {
        unsigned long long nPage = (nEntity >> 8) & 0xFFF;
        if (nPage < (unsigned long long)(ppSparseEnd - ppSparseBegin))
        {
            unsigned int* pPage = ppSparseBegin[nPage];
            if (pPage && (pPage[nEntity & 0xFF] & 0xFFFFF) != 0xFFFFF)
                return true;
        }
        return false;
    }
};

Storage_1407B78F0* Assure(Registry_1407B78F0* pRegistry);   // 0x000000014053D430
// iblis: differs same accessor call with opaque pointer view; the verified prototype returns the object pointer.
struct Notifier_1404E61C0;
void sub_00000001404CAC50(Notifier_1404E61C0* pStorage, int nEntity);   // 0x00000001404CAC50

inline void Notify_1407B78F0(Listener_1407B78F0* pBegin, Listener_1407B78F0* pEnd, Registry_1407B78F0* pRegistry, unsigned int nEntity)
{
    for (Listener_1407B78F0* p = pBegin; p != pEnd; ++p)
        p->pfnCall(p->pContext, pRegistry, nEntity);
}

// Adds the component when the entity lacks it (telling the construct listeners), otherwise tells the update listeners.
// 0x0000000140842C60
void sub_0000000140842C60(Registry_1407B78F0* pRegistry, unsigned int nEntity)
{
    Storage_1407B78F0* pStorage = Assure(pRegistry);
    if (pStorage->Contains(nEntity))
    {
        Notify_1407B78F0(pStorage->pUpdateBegin, pStorage->pUpdateEnd, pRegistry, nEntity);
    }
    else
    {
        sub_00000001404CAC50(reinterpret_cast<Notifier_1404E61C0*>(pStorage), (int)nEntity);
        Notify_1407B78F0(pStorage->pConstructBegin, pStorage->pConstructEnd, pRegistry, nEntity);
    }
}
