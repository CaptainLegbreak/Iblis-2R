// Clears a vector-like range: destroys the elements from begin to end, then sets end back to begin.
struct Vec14059F700
{
    char unk0x00[0x38];
    void* pBegin;   // +0x38
    void* pEnd;     // +0x40
};

struct Object_1405B6F60;
void sub_00000001405B6F60(Object_1405B6F60* pFirst, Object_1405B6F60* pLast);   // 0x00000001405B6F60

// 0x000000014059F700
void sub_000000014059F700(Vec14059F700* pVec)
{
    sub_00000001405B6F60((Object_1405B6F60*)pVec->pBegin, (Object_1405B6F60*)pVec->pEnd);
    pVec->pEnd = pVec->pBegin;
}
