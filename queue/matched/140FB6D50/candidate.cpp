// Refills a 256-sample wavetable from a generator (values between -1 and 1), copies it into the second half and
// repeats the first sample after both halves so lookups can wrap.
#include <string.h>

struct SampleSpan_140FB6D50
{
    float* pSamples;                        // 0x00
    int nCount;                             // 0x08

    SampleSpan_140FB6D50(float* p, int n) : pSamples(p), nCount(n) {}
};

struct Generator_140FB6D50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Fill(const SampleSpan_140FB6D50& tSpan, float fMin, float fMax);
};

struct Wavetable_140FB6D50
{
    char unk0x00[8];
    float* pTable;                          // 0x08

    void Refill(Generator_140FB6D50* pGenerator);
};

// 0x0000000140FB6D50
void Wavetable_140FB6D50::Refill(Generator_140FB6D50* pGenerator)
{
    if (pGenerator)
        pGenerator->Fill(SampleSpan_140FB6D50(pTable, 256), -1.0f, 1.0f);
    memcpy(pTable + 256, pTable, 256 * sizeof(float));
    pTable[512] = pTable[0];
}
