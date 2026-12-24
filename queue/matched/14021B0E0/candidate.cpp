// Compares two records by the signed short at +2: -1, 0 or 1.
struct Rec140261FC0
{
    short nUnk0;
    short nKey;
};

// 0x000000014021B0E0
int sub_000000014021B0E0(const Rec140261FC0* pA, const Rec140261FC0* pB)
{
    short a = pA->nKey;
    short b = pB->nKey;
    if (a < b)
        return -1;
    return a != b;
}
