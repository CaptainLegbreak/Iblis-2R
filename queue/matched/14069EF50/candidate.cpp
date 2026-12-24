// Clears a vector-like range: destroys the elements from begin to end, then sets end back to begin.
struct Vec14070EC50
{
    char unk0x00[0x38];
    void* pBegin;   // +0x38
    void* pEnd;     // +0x40
};

struct Record_14069FE40;
void sub_000000014069FE40(Record_14069FE40* pFirst, Record_14069FE40* pLast);   // 0x000000014069FE40

// 0x000000014069EF50
void sub_000000014069EF50(Vec14070EC50* pVec)
{
    sub_000000014069FE40((Record_14069FE40*)pVec->pBegin, (Record_14069FE40*)pVec->pEnd);
    pVec->pEnd = pVec->pBegin;
}
