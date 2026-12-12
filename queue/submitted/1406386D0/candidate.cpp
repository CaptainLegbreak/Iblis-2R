// Clears a vector-like range: destroys the elements from begin to end, then sets end back to begin.
struct Vec1406386D0
{
    char unk0x00[0x38];
    void* pBegin;   // +0x38
    void* pEnd;     // +0x40
};

void sub_000000014063C440(void* pFirst, void* pLast);   // 0x000000014063C440

// 0x00000001406386D0
void sub_00000001406386D0(Vec1406386D0* pVec)
{
    sub_000000014063C440(pVec->pBegin, pVec->pEnd);
    pVec->pEnd = pVec->pBegin;
}
