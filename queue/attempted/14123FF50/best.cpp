// Serialized size of a message with two optional sub-fields (has-bits at +0x10), plus its unknown fields at +0x08;
// stores the size at +0x14 and returns it.
struct Unknown_14123FF50
{
    void* pUnk00;                           // 0x00
    void* pFields;                          // 0x08
};

struct Message_14123FF50
{
    void* pVtbl;                            // 0x00
    Unknown_14123FF50* pUnknown;            // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    void* pField1;                          // 0x18
    void* pField2;                          // 0x20
};

int sub_0000000140A6BCC0(void* pField);   // 0x0000000140A6BCC0
int sub_0000000140A6CFB0(Unknown_14123FF50** ppUnknown);   // 0x0000000140A6CFB0

// 0x000000014123FF50
int sub_000000014123FF50(Message_14123FF50* pThis)
{
    int nSize = 0;
    unsigned int nHasBits = pThis->nHasBits;
    if (nHasBits & 0xFF)
    {
        if (nHasBits & 1)
        {
            nSize += 1 + sub_0000000140A6BCC0(pThis->pField1);
        }
        if (nHasBits & 2)
        {
            nSize += 1 + sub_0000000140A6BCC0(pThis->pField2);
        }
    }
    if (pThis->pUnknown && pThis->pUnknown->pFields)
    {
        nSize += sub_0000000140A6CFB0(&pThis->pUnknown);
    }
    pThis->nCachedSize = nSize;
    return nSize;
}
