struct Unk1404D7B70
{
    unsigned __int64 nBuckets;              // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    float fMaxLoadFactor;                   // 0x18
};

// 0x00000001404D7B70
Unk1404D7B70* sub_00000001404D7B70(Unk1404D7B70* pThis)
{
    pThis->nBuckets = 8;
    pThis->p10 = nullptr;
    pThis->p08 = nullptr;
    pThis->fMaxLoadFactor = 1.0f;
    return pThis;
}
