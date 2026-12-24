struct Unk14048B420
{
    unsigned __int64 nBuckets;              // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    float fMaxLoadFactor;                   // 0x18
};

// 0x000000014048B420
Unk14048B420* sub_000000014048B420(Unk14048B420* pThis)
{
    pThis->nBuckets = 8;
    pThis->p10 = nullptr;
    pThis->p08 = nullptr;
    pThis->fMaxLoadFactor = 1.0f;
    return pThis;
}
