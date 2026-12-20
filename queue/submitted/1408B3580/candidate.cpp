// Ported by tools/clone_port.py from the verified 0x0000000140828A30 (sub_0000000140828A30): the same code once relocations are masked.
struct Registry_140828A30;

struct Listener_140828A30
{
    void (*pfnCall)(void* pContext, Registry_140828A30* pRegistry, unsigned int nEntity);
    void* pContext;
};

struct Storage_140828A30
{
    void* pVtbl;                                // 0x00
    unsigned int** ppSparseBegin;               // 0x08
    unsigned int** ppSparseEnd;                 // 0x10
    char aUnk18[0x20];
    Listener_140828A30* pConstructBegin;        // 0x38
    Listener_140828A30* pConstructEnd;          // 0x40
    char aUnk48[0x20];
    Listener_140828A30* pUpdateBegin;           // 0x68
    Listener_140828A30* pUpdateEnd;             // 0x70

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

Storage_140828A30* sub_00000001405A96A0(Registry_140828A30* pRegistry);   // 0x00000001405A96A0
// iblis: differs same accessor call with opaque pointer view; the verified prototype returns the object pointer.
struct Notifier_140554A70;
void sub_00000001405394F0(Notifier_140554A70* pStorage, int nEntity);   // 0x00000001405394F0

inline void Notify_140828A30(Listener_140828A30* pBegin, Listener_140828A30* pEnd, Registry_140828A30* pRegistry, unsigned int nEntity)
{
    for (Listener_140828A30* p = pBegin; p != pEnd; ++p)
        p->pfnCall(p->pContext, pRegistry, nEntity);
}

// Adds the component when the entity lacks it (telling the construct listeners), otherwise tells the update listeners.
// 0x00000001408B3580
void sub_00000001408B3580(Registry_140828A30* pRegistry, unsigned int nEntity)
{
    Storage_140828A30* pStorage = sub_00000001405A96A0(pRegistry);
    if (pStorage->Contains(nEntity))
    {
        Notify_140828A30(pStorage->pUpdateBegin, pStorage->pUpdateEnd, pRegistry, nEntity);
    }
    else
    {
        sub_00000001405394F0(reinterpret_cast<Notifier_140554A70*>(pStorage), (int)nEntity);
        Notify_140828A30(pStorage->pConstructBegin, pStorage->pConstructEnd, pRegistry, nEntity);
    }
}
