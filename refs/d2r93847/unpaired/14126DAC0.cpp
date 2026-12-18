// The end of the span the inner object at +0x28 returns (its start plus its length).

struct sub_000000014126DAC0_Span
{
    char* pData;                                     // +0x00
    unsigned long long nSize;                        // +0x08
    unsigned long long nCapacity;                    // +0x10
};

struct sub_000000014126DAC0_Inner
{
    char _unk0x00[0x8];

    sub_000000014126DAC0_Span* Get(sub_000000014126DAC0_Span* pSpan);   // 0x000000014126D9C0
};

struct sub_000000014126DAC0_Object
{
    char _unk0x00[0x28];
    sub_000000014126DAC0_Inner tInner;                      // +0x28

    char* GetEnd();
};

// 0x000000014126DAC0
char* sub_000000014126DAC0_Object::GetEnd()
{
    sub_000000014126DAC0_Span tSpan;
    sub_000000014126DAC0_Span* pSpan = tInner.Get(&tSpan);
    return pSpan->pData + pSpan->nSize;
}
