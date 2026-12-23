// Clears a vector-like range: destroys the elements from begin to end, then sets end back to begin.
struct Vec1405A0380
{
    char unk0x00[0x38];
    void* pBegin;   // +0x38
    void* pEnd;     // +0x40
};

void sub_00000001405B70D0(void* pFirst, void* pLast);   // 0x00000001405B70D0

// 0x00000001405A0380
void sub_00000001405A0380(Vec1405A0380* pVec)
{
    sub_00000001405B70D0(pVec->pBegin, pVec->pEnd);
    pVec->pEnd = pVec->pBegin;
}
