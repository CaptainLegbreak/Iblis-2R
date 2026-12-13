int sub_0000000140A6CFB0(void* pField);   // 0x0000000140A6CFB0

struct Repeated_1412BEDC0 { void* p0; long long nSize; };
struct Message_1412BEDC0
{
    void* pVtbl;                       // 0x00
    Repeated_1412BEDC0* pRepeated;     // 0x08
    unsigned int nHasBits;             // 0x10
    int nCachedSize;                   // 0x14
};

// 0x00000001412BEDC0
int sub_00000001412BEDC0(Message_1412BEDC0* pThis)
{
    int nSize = 0;
    unsigned int nHasBits = pThis->nHasBits;
    if (nHasBits & 0xFF)
    {
        nSize = (nHasBits & 1) * 2;
        if (nHasBits & 2)
            nSize += 2;
        if (nHasBits & 4)
            nSize += 2;
    }
    if (pThis->pRepeated && pThis->pRepeated->nSize)
        nSize += sub_0000000140A6CFB0(&pThis->pRepeated);
    pThis->nCachedSize = nSize;
    return nSize;
}
