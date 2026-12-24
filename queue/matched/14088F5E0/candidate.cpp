// Hands a copy of the four-pair range at +0x08 to the worker.

struct PointerPair
{
    void* pFirst;   // 0x00
    void* pSecond;  // 0x08
};

struct PairRange
{
    PointerPair tA;     // 0x00
    PointerPair tB;     // 0x10
    PointerPair tC;     // 0x20
    PointerPair tD;     // 0x30
};

struct PairRangeHolder
{
    char unk0x00[0x8];      // 0x00
    PairRange tRange;       // 0x08
};

void sub_000000014088EDC0(const PairRange& tRange);   // 0x000000014088EDC0

// 0x000000014088F5E0
void sub_000000014088F5E0(PairRangeHolder* pHolder)
{
    sub_000000014088EDC0(PairRange(pHolder->tRange));
}
