// Clears a vector-like range: destroys the elements from begin to end, then sets end back to begin.
struct Vec1405A0380
{
    char unk0x00[0x38];
    void* pBegin;   // +0x38
    void* pEnd;     // +0x40
};

struct Entry_140548600;
void sub_0000000140548600(Entry_140548600* pFirst, Entry_140548600* pLast);   // 0x0000000140548600

// 0x0000000140531A50
void sub_0000000140531A50(Vec1405A0380* pVec)
{
    sub_0000000140548600((Entry_140548600*)pVec->pBegin, (Entry_140548600*)pVec->pEnd);
    pVec->pEnd = pVec->pBegin;
}
