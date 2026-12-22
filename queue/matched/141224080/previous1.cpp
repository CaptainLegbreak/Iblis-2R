struct Unknown_14074CA20
{
    void* p0;                  // 0x00
    void* p8;                  // 0x08
};

void sub_0000000140A7C490(int nKind, int nId, void* pEvent);   // 0x0000000140A7C490
void Forward(Unknown_14074CA20** ppInner, void* pArg);   // 0x0000000140A6CB10

struct Message_141224080
{
    void* p0;                          // 0x00
    Unknown_14074CA20* pInner;         // 0x08
    unsigned int aHasBits[1];          // 0x10
    int nCachedSize;                   // 0x14
    int nFirst;                        // 0x18
    int nSecond;                       // 0x1C
    int nThird;                        // 0x20

    bool HasFirst() const { return (aHasBits[0] & 0x1u) != 0; }
    bool HasSecond() const { return (aHasBits[0] & 0x2u) != 0; }
    bool HasThird() const { return (aHasBits[0] & 0x4u) != 0; }
};

// Writes fields 1, 2 and 3 (32-bit integers) when present, then any unknown fields.
// 0x0000000141224080
void sub_0000000141224080(Message_141224080* pSelf, void* pOutput)
{
    if (pSelf->HasFirst())
        sub_0000000140A7C490(1, pSelf->nFirst, pOutput);
    if (pSelf->HasSecond())
        sub_0000000140A7C490(2, pSelf->nSecond, pOutput);
    if (pSelf->HasThird())
        sub_0000000140A7C490(3, pSelf->nThird, pOutput);
    if (pSelf->pInner && pSelf->pInner->p8)
        Forward(&pSelf->pInner, pOutput);
}
