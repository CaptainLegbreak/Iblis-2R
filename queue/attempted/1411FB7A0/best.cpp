struct Unknown_1411FB7A0
{
    void* pFields;
    int Measure();   // 0x0000000140A6CFB0
};

struct Msg_1411FB7A0
{
    void* pVtbl;
    Unknown_1411FB7A0 tUnknown;   // 0x08
    unsigned int nHasBits;   // 0x10
    int nCachedSize;   // 0x14
    const void* pField;   // 0x18
};

extern Msg_1411FB7A0* g_0000000141E0FDF8;   // 0x0000000141E0FDF8
int sub_00000001411FE3D0(const void* pMessage);   // 0x00000001411FE3D0

// Computes the byte size: the one sub-message field, then the unknown fields; caches it.
// 0x00000001411FB7A0
int sub_00000001411FB7A0(Msg_1411FB7A0* pThis)
{
    unsigned int nHasBits = pThis->nHasBits;
    unsigned int nSize = 0;
    if ((unsigned char)nHasBits)
    {
        if (nHasBits & 1)
            nSize = 1 + sub_00000001411FE3D0(pThis->pField ? pThis->pField : g_0000000141E0FDF8->pField);
    }
    if (pThis->tUnknown.pFields && ((void**)pThis->tUnknown.pFields)[1])
        nSize += pThis->tUnknown.Measure();
    pThis->nCachedSize = nSize;
    return nSize;
}
