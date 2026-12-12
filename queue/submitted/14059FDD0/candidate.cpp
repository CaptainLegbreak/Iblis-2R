// Clears a vector-like range: destroys the elements from begin to end, then sets end back to begin.
struct Vec14059FDD0
{
    char unk0x00[0x38];
    void* pBegin;   // +0x38
    void* pEnd;     // +0x40
};

void sub_00000001405B7050(void* pFirst, void* pLast);   // 0x00000001405B7050

// 0x000000014059FDD0
void sub_000000014059FDD0(Vec14059FDD0* pVec)
{
    sub_00000001405B7050(pVec->pBegin, pVec->pEnd);
    pVec->pEnd = pVec->pBegin;
}
