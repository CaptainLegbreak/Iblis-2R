struct Node_1412204D0
{
    void* p0;
    void* p8;
};

struct Unknown_14074CA20;
int Size(Unknown_14074CA20** ppUnknown);   // 0x0000000140A6CFB0

struct Metadata_1412204D0
{
    Node_1412204D0* pNode;
};

struct Sub_1412138B0;
int sub_000000014118F2C0(Sub_1412138B0* pSub);   // 0x000000014118F2C0

struct Message_1412138B0;
extern Message_1412138B0* g_0000000141E0FF20;   // 0x0000000141E0FF20

struct Message_1412138B0
{
    void* pVtbl;
    Metadata_1412204D0 tMetadata;           // 0x08
    unsigned int aHasBits[1];               // 0x10
    int nCachedSize;                        // 0x14
    Sub_1412138B0* pSub;                    // 0x18

    const Sub_1412138B0& sub() const { return pSub ? *pSub : *g_0000000141E0FF20->pSub; }
    int ByteSize();
};

// Lite message size: the framed sub-message, four two-byte fields and one five-byte field when present, then any
// unknown fields; caches the total.
// 0x00000001412138B0
int Message_1412138B0::ByteSize()
{
    int nTotal = 0;
    if (aHasBits[0] & 0xFF)
    {
        if (aHasBits[0] & 0x1)
            nTotal += 1 + sub_000000014118F2C0(const_cast<Sub_1412138B0*>(&sub()));
        if (aHasBits[0] & 0x2)
            nTotal += 1 + 1;
        if (aHasBits[0] & 0x4)
            nTotal += 1 + 1;
        if (aHasBits[0] & 0x8)
            nTotal += 1 + 1;
        if (aHasBits[0] & 0x10)
            nTotal += 1 + 4;
        if (aHasBits[0] & 0x20)
            nTotal += 1 + 1;
    }
    if (tMetadata.pNode && tMetadata.pNode->p8)
        nTotal += Size(reinterpret_cast<Unknown_14074CA20**>(&tMetadata.pNode));
    nCachedSize = nTotal;
    return nTotal;
}
