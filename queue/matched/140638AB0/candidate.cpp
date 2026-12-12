// Moves the last 32-byte element into slot nIndex and drops the last element.
struct __declspec(align(16)) Elem140638AB0
{
    long long aValues[4];
};

struct Vec140638AB0
{
    char unk0x00[0x38];
    Elem140638AB0* pBegin;   // +0x38
    Elem140638AB0* pEnd;     // +0x40
};

// 0x0000000140638AB0
void sub_0000000140638AB0(Vec140638AB0* pVec, unsigned long long nIndex)
{
    Elem140638AB0 last = pVec->pEnd[-1];
    pVec->pBegin[nIndex] = last;
    --pVec->pEnd;
}
