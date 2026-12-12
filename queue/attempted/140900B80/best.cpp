// Hands a copy of the four-pair range at +0x08 to the worker.

struct PointerPair
{


    void* pFirst;   // 0x00
    void* pSecond;  // 0x08
};

struct PairRange
{
    PairRange() {}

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

void sub_0000000140900360(PairRange* pRange);   // 0x0000000140900360

// 0x0000000140900B80
void sub_0000000140900B80(PairRangeHolder* pHolder)
{
    PairRange tRange = pHolder->tRange;
    sub_0000000140900360(&tRange);
}
