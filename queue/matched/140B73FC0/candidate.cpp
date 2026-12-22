struct Range_140B73FC0
{
    unsigned long long nStart;              // 0x00
    unsigned int nSize;                     // 0x08

    Range_140B73FC0(unsigned long long n, unsigned int s) : nStart(n), nSize(s) {}
};
// A 40-bit number, highest byte first.
__forceinline unsigned long long ReadOffset(const unsigned char* p)
{
    unsigned long long n = p[0];
    n = (n << 8) | p[1];
    n = (n << 8) | p[2];
    n = (n << 8) | p[3];
    n = (n << 8) | p[4];
    return n;
}
// A 32-bit number, lowest byte first.
__forceinline unsigned int ReadSize(const unsigned char* p)
{
    unsigned int n = p[3];
    n = (n << 8) | p[2];
    n = (n << 8) | p[1];
    n = (n << 8) | p[0];
    return n;
}
#pragma pack(push, 1)
struct Span_140B73FC0
{
    unsigned char aKey[9];                  // 0x00
    unsigned char aOffset[5];               // 0x09
    unsigned char aSize[4];                 // 0x0E
};
struct Update_140B73FC0
{
    unsigned char aKey[9];                  // 0x00
    unsigned char aOffset[5];               // 0x09
    unsigned int nSize;                     // 0x0E
    unsigned char nType;                    // 0x12

    Range_140B73FC0 Range() const
    {
        return Range_140B73FC0(ReadOffset(aOffset), nSize);
    }
};
#pragma pack(pop)

struct KeyState_140B73FC0
{
    char pad_0000[0x130];
    unsigned int nEdges;                    // 0x130

    void sub_0000000140B743A0();   // 0x0000000140B743A0
    void sub_0000000140B74470(unsigned char nType, const Range_140B73FC0* pRange);   // 0x0000000140B74470
    void Apply(const Update_140B73FC0& tUpdate)
    {
        const Range_140B73FC0 tRange = tUpdate.Range();
        sub_0000000140B74470(tUpdate.nType, &tRange);
    }
    void sub_0000000140B73FC0(const Span_140B73FC0* pSpans, const Span_140B73FC0* pSpansEnd, const Update_140B73FC0* const* ppQueued, const Update_140B73FC0* const* ppQueuedEnd,
        const Update_140B73FC0* pUpdates, const Update_140B73FC0* pUpdatesEnd);   // 0x0000000140B73FC0
};

// Builds what is known of a key from its spans in the index and the updates noted since, the queued ones first.
// 0x0000000140B73FC0
void KeyState_140B73FC0::sub_0000000140B73FC0(const Span_140B73FC0* pSpans, const Span_140B73FC0* pSpansEnd, const Update_140B73FC0* const* ppQueued, const Update_140B73FC0* const* ppQueuedEnd,
    const Update_140B73FC0* pUpdates, const Update_140B73FC0* pUpdatesEnd)
{
    nEdges = 0;
    if (pSpans != nullptr && pSpansEnd > pSpans)
    {
        const Span_140B73FC0* pSpan = pSpans;
        Range_140B73FC0 tRange = { ReadOffset(pSpan->aOffset), ReadSize(pSpan->aSize) };
        ++pSpan;
        if (pSpan == pSpansEnd)
        {
            sub_0000000140B74470(1, &tRange);
        }
        else
        {
            sub_0000000140B74470(2, &tRange);
            do
            {
                tRange.nStart = ReadOffset(pSpan->aOffset);
                tRange.nSize = ReadSize(pSpan->aSize);
                ++pSpan;
                sub_0000000140B74470(6, &tRange);
            } while (pSpan != pSpansEnd);
        }
    }
    if (ppQueued != nullptr && ppQueuedEnd > ppQueued)
    {
        for (; ppQueued != ppQueuedEnd; ++ppQueued)
            Apply(**ppQueued);
    }
    if (pUpdates != nullptr && pUpdatesEnd > pUpdates)
    {
        for (; pUpdates != pUpdatesEnd; ++pUpdates)
            Apply(*pUpdates);
    }
    sub_0000000140B743A0();
}
