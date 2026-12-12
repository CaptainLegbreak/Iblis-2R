// The distance between two positions of a ring of 0x201 slots: each position's offset from the ring's head (wrapping
// past the end), subtracted.
struct sub_0000000140519C40_Ring
{
    unsigned long long nHead;               // 0x00
};

struct sub_0000000140519C40_Iterator
{
    const sub_0000000140519C40_Ring* pRing; // 0x00
    unsigned long long nPos;                // 0x08

    unsigned long long GetOffset() const
    {
        return (nPos < pRing->nHead ? nPos + 0x201 : nPos) - pRing->nHead;
    }
};

// 0x0000000140519C40
long long sub_0000000140519C40(const sub_0000000140519C40_Iterator* pLeft, const sub_0000000140519C40_Iterator* pRight)
{
    return pLeft->GetOffset() - pRight->GetOffset();
}
