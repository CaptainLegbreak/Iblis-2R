struct Unknown_1411FB360
{
    void* pFields;
    int Measure();   // 0x0000000140A6CFB0
};

struct Msg_1411FB360
{
    void* pVtbl;
    Unknown_1411FB360 tUnknown;   // 0x08
    unsigned int nHasBits;   // 0x10
    int nCachedSize;   // 0x14
    const void* pField;   // 0x18
};

extern Msg_1411FB360* g_0000000141E0FDF0;   // 0x0000000141E0FDF0
int sub_000000014118E1C0(const void* pMessage);   // 0x000000014118E1C0

// Computes the byte size: the one sub-message field, then the unknown fields; caches it.
// 0x00000001411FB360
int sub_00000001411FB360(Msg_1411FB360* pThis)
{
    unsigned int nHasBits = pThis->nHasBits;
    unsigned int nSize = 0;
    if ((unsigned char)nHasBits)
    {
        if (nHasBits & 1)
            nSize = 1 + sub_000000014118E1C0(pThis->pField ? pThis->pField : g_0000000141E0FDF0->pField);
    }
    if (pThis->tUnknown.pFields && ((void**)pThis->tUnknown.pFields)[1])
        nSize += pThis->tUnknown.Measure();
    pThis->nCachedSize = nSize;
    return nSize;
}
