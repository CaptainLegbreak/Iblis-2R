// Clears a vector-like range: destroys the elements from begin to end, then sets end back to begin.
struct Vec14070EC50
{
    char unk0x00[0x38];
    void* pBegin;   // +0x38
    void* pEnd;     // +0x40
};

struct Record_14070FB40;
void sub_000000014070FB40(Record_14070FB40* pFirst, Record_14070FB40* pLast);   // 0x000000014070FB40

// 0x000000014070EC50
void sub_000000014070EC50(Vec14070EC50* pVec)
{
    sub_000000014070FB40((Record_14070FB40*)pVec->pBegin, (Record_14070FB40*)pVec->pEnd);
    pVec->pEnd = pVec->pBegin;
}
