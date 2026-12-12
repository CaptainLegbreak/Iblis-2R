// Moves the last 32-byte element into slot nIndex and drops the last element.
struct Elem140576520
{
    long long aValues[4];
};

struct Vec140576520
{
    char unk0x00[0x38];
    Elem140576520* pBegin;   // +0x38
    Elem140576520* pEnd;     // +0x40
};

// 0x0000000140576520
void sub_0000000140576520(Vec140576520* pVec, unsigned long long nIndex)
{
    Elem140576520 last = pVec->pEnd[-1];
    pVec->pBegin[nIndex] = last;
    --pVec->pEnd;
}
