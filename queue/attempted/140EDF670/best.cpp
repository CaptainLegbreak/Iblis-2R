// One merge step of a merge sort job: merges two sorted runs of 8-byte records (ordered by their first 32 bits) from
// this pass's buffer into the other buffer, starting at the job's offset.
typedef unsigned int uint32_t;
typedef unsigned long long uintptr_t;

struct Record_140EDF670
{
    uint32_t nKey;                          // 0x00
    uint32_t nValue;                        // 0x04
};

// One of the two ping-pong buffers.
struct Buffer_140EDF670
{
    Record_140EDF670* pRecords;             // 0x00
    void* pReserved;                        // 0x08
};

struct MergeJob_140EDF670
{
    char pad0[0x70];
    uint32_t nPass;                         // 0x70
    uint32_t nStart;                        // 0x74
    uint32_t n78;                           // 0x78
    uint32_t nLeftCount;                    // 0x7C
    uint32_t nRightCount;                   // 0x80
};

struct Sorter_140EDF670
{
    char pad0[0xF1];
    char aStorage[1];                       // 0xF1, the buffers start at the next 8-byte boundary

    Buffer_140EDF670* Buffers()
    {
        return reinterpret_cast<Buffer_140EDF670*>((reinterpret_cast<uintptr_t>(aStorage) + 7) & ~7ull);
    }

    void Merge(const MergeJob_140EDF670* pJob);
};

// 0x0000000140EDF670
void Sorter_140EDF670::Merge(const MergeJob_140EDF670* pJob)
{
    Buffer_140EDF670* pBuffers = Buffers();
    const uint32_t nPass = pJob->nPass;
    Record_140EDF670* pSource = pBuffers[nPass & 1].pRecords;
    Record_140EDF670* pOut = pBuffers[(nPass - 1) & 1].pRecords + pJob->nStart;
    Record_140EDF670* pLeft = pSource + pJob->nStart;
    // the run lengths are turned into 32-bit byte counts, as the original does
    Record_140EDF670* pLeftEnd = reinterpret_cast<Record_140EDF670*>(reinterpret_cast<char*>(pLeft) + pJob->nLeftCount * 8u);
    Record_140EDF670* pRight = pSource + (pJob->nStart + pJob->nLeftCount);
    Record_140EDF670* pRightEnd = reinterpret_cast<Record_140EDF670*>(reinterpret_cast<char*>(pRight) + pJob->nRightCount * 8u);
    while (pLeft < pLeftEnd && pRight < pRightEnd)
    {
        const bool bLeft = pLeft->nKey < pRight->nKey;
        *pOut = *(bLeft ? pLeft : pRight);
        if (bLeft)
            ++pLeft;
        else
            ++pRight;
        ++pOut;
    }
    while (pLeft < pLeftEnd)
        *pOut++ = *pLeft++;
    while (pRight < pRightEnd)
        *pOut++ = *pRight++;
}
