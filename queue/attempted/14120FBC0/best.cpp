struct Unknown_14074CA20
{
    void* p0;                  // 0x00
    void* p8;                  // 0x08
};

struct Sub_14120FBC0;

struct Message_14120FBC0
{
    void* p0;                          // 0x00
    Unknown_14074CA20* pInner;         // 0x08
    unsigned int aHasBits[1];          // 0x10
    int nCachedSize;                   // 0x14
    Sub_14120FBC0* pSub;               // 0x18
    unsigned long long nValue;         // 0x20

    bool HasSub() const { return (aHasBits[0] & 0x1u) != 0; }
    bool HasValue() const { return (aHasBits[0] & 0x2u) != 0; }
    bool HasFlag() const { return (aHasBits[0] & 0x4u) != 0; }
};

extern Message_14120FBC0* g_0000000141E0FF18;   // 0x0000000141E0FF18
int sub_000000014118E1C0(Sub_14120FBC0* pSub);   // 0x000000014118E1C0
int sub_0000000140A6BCC0(unsigned long long nValue);   // 0x0000000140A6BCC0
int sub_0000000140A6CFB0(Unknown_14074CA20** ppInner);   // 0x0000000140A6CFB0

// Computes and caches the serialized size: field 1 (message), field 2 (varint), field 3 (bool), then unknown fields.
// 0x000000014120FBC0
int sub_000000014120FBC0(Message_14120FBC0* pSelf)
{
    int nTotal = 0;
    if (pSelf->aHasBits[0] & 0xFFu)
    {
        if (pSelf->HasSub())
            nTotal = 1 + sub_000000014118E1C0(pSelf->pSub != nullptr ? pSelf->pSub : g_0000000141E0FF18->pSub);
        if (pSelf->HasValue())
            nTotal += 1 + sub_0000000140A6BCC0(pSelf->nValue);
        if (pSelf->HasFlag())
            nTotal += 1 + 1;
    }
    if (pSelf->pInner && pSelf->pInner->p8)
        nTotal += sub_0000000140A6CFB0(&pSelf->pInner);
    pSelf->nCachedSize = nTotal;
    return nTotal;
}
