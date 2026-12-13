// Computes a generated message's encoded size: two bytes for each of its four present boolean fields, plus its
// unknown fields; caches and returns it.
struct Unknown_14074CA20
{
    void* p0;                  // 0x00
    void* p8;                  // 0x08
};

struct Message_14118B150
{
    void* pVtbl;                         // 0x00
    Unknown_14074CA20* pUnknown;         // 0x08
    unsigned int nHasBits;               // 0x10
    int nCachedSize;                     // 0x14

    bool HasA() const { return (nHasBits & 1) != 0; }
    bool HasB() const { return (nHasBits >> 1) & 1; }
    bool HasC() const { return (nHasBits >> 2) & 1; }
    bool HasD() const { return (nHasBits >> 3) & 1; }
};

int sub_0000000140A6CFB0(Unknown_14074CA20** ppUnknown);   // 0x0000000140A6CFB0

// 0x000000014118B150
int sub_000000014118B150(Message_14118B150* pThis)
{
    int nSize = 0;
    if (pThis->nHasBits & 0xFF)
    {
        if (pThis->HasA())
            nSize += 2;
        if (pThis->HasB())
            nSize += 2;
        if (pThis->HasC())
            nSize += 2;
        if (pThis->HasD())
            nSize += 2;
    }
    if (pThis->pUnknown && pThis->pUnknown->p8)
        nSize += sub_0000000140A6CFB0(&pThis->pUnknown);
    pThis->nCachedSize = nSize;
    return nSize;
}
