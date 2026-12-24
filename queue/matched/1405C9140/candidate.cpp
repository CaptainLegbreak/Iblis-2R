// Moves the last 32-byte element into slot nIndex and drops the last element.
struct __declspec(align(16)) Elem1405C9140
{
    long long aValues[4];
};

struct Vec140638AB0
{
    char unk0x00[0x38];
    Elem1405C9140* pBegin;   // +0x38
    Elem1405C9140* pEnd;     // +0x40
};

// 0x00000001405C9140
void sub_00000001405C9140(Vec140638AB0* pVec, unsigned long long nIndex)
{
    Elem1405C9140 last = pVec->pEnd[-1];
    pVec->pBegin[nIndex] = last;
    --pVec->pEnd;
}
