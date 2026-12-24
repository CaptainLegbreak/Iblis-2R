// Clears a vector-like range: destroys the elements from begin to end, then sets end back to begin.
struct Vec14059F700
{
    char unk0x00[0x38];
    void* pBegin;   // +0x38
    void* pEnd;     // +0x40
};

struct Object_140548490;
void sub_0000000140548490(Object_140548490* pFirst, Object_140548490* pLast);   // 0x0000000140548490

// 0x0000000140530DD0
void sub_0000000140530DD0(Vec14059F700* pVec)
{
    sub_0000000140548490((Object_140548490*)pVec->pBegin, (Object_140548490*)pVec->pEnd);
    pVec->pEnd = pVec->pBegin;
}
