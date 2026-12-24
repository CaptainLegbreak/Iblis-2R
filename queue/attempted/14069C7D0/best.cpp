struct Ref_14069C7D0
{
    void* pObject;

    Ref_14069C7D0(const Ref_14069C7D0& other) : pObject(other.pObject) {}
};

struct Range_14069C7D0
{
    char pad000[0x100];
    float fMin;                             // 0x100
    float fMax;                             // 0x104
};

Range_14069C7D0* sub_000000014069E540(void* pFirst, void* pSecond, void* pThird, Ref_14069C7D0 ref);   // 0x000000014069E540

// 0x000000014069C7D0
Range_14069C7D0* sub_000000014069C7D0(void* pFirst, void* pSecond, void* pThird, Ref_14069C7D0 ref)
{
    Range_14069C7D0* pRange = sub_000000014069E540(pFirst, pSecond, pThird, ref);
    float fLow = pRange->fMin;
    float fHigh = pRange->fMax;
    pRange->fMin = fLow < fHigh ? fLow : fHigh;
    pRange->fMax = fLow > fHigh ? fLow : fHigh;
    return pRange;
}
