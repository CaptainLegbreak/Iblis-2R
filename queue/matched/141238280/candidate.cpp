// Ported by tools/clone_port.py from the verified 0x00000001411614C0 (sub_00000001411614C0): the same code once relocations are masked.
struct Unknown_1406DCD20
{
    void* p0;                               // 0x00
    void* p8;                               // 0x08 (non-null when there are unknown fields)
};

struct Sub1_1411614C0;
struct Sub2_1411614C0;

struct Deletable_0000000141234D00
{
    void* pVtbl;                            // 0x00
    Unknown_1406DCD20* pUnknown;            // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    Sub1_1411614C0* pFirst;                 // 0x18
    Sub2_1411614C0* pSecond;                // 0x20
};

extern Deletable_0000000141234D00* ActiveChannelDescription_default_instance_;   // 0x0000000141D212E8
int MessageSize_141128C20(Sub1_1411614C0* pMessage);   // 0x0000000141128C20
int sub_00000001411295A0(Sub2_1411614C0* pMessage);   // 0x00000001411295A0
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)
int Size(Unknown_1406DCD20** ppUnknown);   // 0x00000001409F32A0

// Computes the serialized size (both optional sub-messages, then unknown fields) and caches it at +0x14.
// 0x0000000141238280
int sub_0000000141238280(Deletable_0000000141234D00* pThis)
{
    int nSize = 0;
    unsigned int nBits = pThis->nHasBits;
    if (static_cast<unsigned char>(nBits))
    {
        Deletable_0000000141234D00* pDefault = ActiveChannelDescription_default_instance_;
        if (nBits & 1)
            nSize = MessageSize_141128C20(pThis->pFirst ? pThis->pFirst : pDefault->pFirst) + 1;
        bool bSecond = (pThis->nHasBits >> 1) & 1;
        if (bSecond)
            nSize += 1 + sub_00000001411295A0(pThis->pSecond ? pThis->pSecond : pDefault->pSecond);
    }
    if (pThis->pUnknown && pThis->pUnknown->p8)
        nSize += Size(&pThis->pUnknown);
    pThis->nCachedSize = nSize;
    return nSize;
}
