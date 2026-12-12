struct Ref_14070C4A0
{
    void* pObject;

    Ref_14070C4A0(const Ref_14070C4A0& other) : pObject(other.pObject) {}
};

struct Range_14070C4A0
{
    char pad000[0x100];
    float fMin;                             // 0x100
    float fMax;                             // 0x104
};

Range_14070C4A0* sub_000000014070E240(void* pFirst, void* pSecond, void* pThird, Ref_14070C4A0 ref);   // 0x000000014070E240

// 0x000000014070C4A0
Range_14070C4A0* sub_000000014070C4A0(void* pFirst, void* pSecond, void* pThird, Ref_14070C4A0 ref)
{
    Range_14070C4A0* pRange = sub_000000014070E240(pFirst, pSecond, pThird, ref);
    float fLow = pRange->fMin;
    float fHigh = pRange->fMax;
    pRange->fMin = fLow < fHigh ? fLow : fHigh;
    pRange->fMax = fLow > fHigh ? fLow : fHigh;
    return pRange;
}
